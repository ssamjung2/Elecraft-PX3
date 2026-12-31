# PX3 firmware 01.48: spectrum processing

> Part of the [PX3 technical analysis](../README.md). Static analysis of firmware **01.48**; **not verified on hardware**. See *Method and open questions* at the end for what is confirmed vs. still open.

## At a glance

```mermaid
flowchart TD
    A["KX3 I/Q audio (quadrature)"] --> B["Audio codec"]
    B --> C["DCI ISR (0x2A640)<br/>reads RXBUF0–3, packs I/Q"]
    C --> D["Sample buffer @ 0x2000<br/>8 bytes/sample, idx 0x549A"]
    D --> E["Transform to frequency (0x1728E)<br/>~1024-pt, software float; radix/window unconfirmed"]
    E --> F["Magnitude → dB (0x180D4)<br/>floor ~ -150 dBm"]
    F --> G["Average / peak hold<br/>#AVG, #PKM"]
    G --> H["Map to 480 columns (0x26CD6 region)<br/>REF = bottom, SCALE = range"]
    H --> I["LCD render (0x161E8)<br/>480 x 272"]
    I --> J["Waterfall (#DSM1)<br/>colour by level, scrolls down"]
    FE["Front-end conditioning (per-band)<br/>gain 0x53E8, OSB correction 0x5384<br/>(per-frame, before transform)"] -.-> E
```


Each box names the firmware routine that carries out that stage. The dB conversion is the step with the firmest evidence; the transform in the middle is the least pinned down.

## I/Q acquisition

The KX3 sends quadrature receive audio (I and Q) to a codec on the PX3. The firmware reads it through the dsPIC33E’s DCI (Data Converter Interface), the same peripheral that drives an audio codec.

The DCI interrupt handler at `0x2A640` runs once per sample frame and reads four receive slots: `RXBUF0`–`RXBUF3` at `0x0290`, `0x0292`, `0x0294`, and `0x0296`. It assembles two values — I from the first slot pair and Q from the second — shifts each into a 32-bit word, and stores them in a sample buffer in RAM that begins at `0x2000`, eight bytes per sample (I then Q). The running write index is in `0x549A`.

The DCI is set up at `0x2AA10`, which configures `DCICON1` at `0x0280`. The bit-clock generator (`DCICON3`, `0x0284`) is left at zero, so the codec supplies the sample clock rather than the dsPIC generating it. Capture is DMA-assisted: the per-frame routine brackets each acquisition by toggling DMA through `0x192CA` (DMA control registers `0x0820` / `0x0822`), so moving codec frames into the `0x2000` buffer overlaps the processing rather than tying up the CPU.

So I and Q arrive as a stereo pair, one channel each. The same I/Q also appears at the PX3’s RX I/Q PC jack, which passes the signal through to a computer (per the Owner’s Manual).

## The transform

Once a block of I/Q samples is collected, the firmware transforms it from time to frequency. This happens inside the large routine at `0x1728E`, which the main loop reaches every pass through `0x14202`; the same routine also parses incoming serial commands. The work is done in software floating point, and it calls the magnitude and dB stage below (`0x1728E` then `0x187D2` then `0x180D4`) — which confirms that stage is on the real per-frame path, not just a test command.

Going deeper did not turn up a classic, separate FFT routine or a twiddle-factor table. No table of sine/cosine factors exists in program memory in Q15, Q31, or IEEE-754 float form, so the factors are computed on the fly in software float rather than looked up. (An earlier guess that a sine table sits at `0x4DF6` is retracted.) The transform instead appears to be inlined in the float-heavy loops of `0x1728E`, working through a buffer that is cleared with a count of `0x400` = 1024 (via `0x170B4`).

That 1024-wide buffer lines up with the resolution the Owner’s Manual specifies: resolution bandwidth = span / 450, with an 8 Hz minimum. At roughly an 8 kHz I/Q bandwidth, 8000 / 1024 ≈ 8 Hz per bin, so the \~1024-point size is now supported by two independent clues — the buffer count and the RBW spec. What I still could not pin down is the transform’s radix and its window function.

## Magnitude and dB conversion

Each frequency bin is then turned into a level in decibels. This is done in software floating point by the routine at `0x180D4`, driven by `0x187D2`. The surrounding code (around `0x18128`) is full of IEEE-754 float constants, including `0xC3160000` = −150.0 and `0x43160000` = +150.0, plus a pair at ±2848.

The −150.0 reads as a floor in dBm: when a bin’s power is effectively zero, the log result is clamped to about −150 dBm instead of running to negative infinity. That lines up with the front end: the `#REF` reference level spans −170 to +010 dBm, and the display bottoms out in that same region.

So the output of this stage is one dB value per bin, on an absolute dBm scale (with the KX3’s preamp and attenuator accounted for, per the Owner’s Manual’s note on absolute level accuracy). The exact magnitude formula (the expected sum of I and Q squared) and the role of the ±2848 constant are not yet confirmed from the code.

## Frequency to pixels

The display is 480 x 272 pixels (`0x1E0` x `0x110`), and the width constant `0x1E0` runs all through the rendering code. The spectrum occupies the full 480-pixel width, so the chain’s per-bin dB values are mapped onto 480 columns. The rendering region around `0x26CD6`–`0x26E78` reads the processed data and walks the 480-wide display.

The two axes map like this:

- **Horizontal = frequency.** The center frequency sits at the middle column; the span is spread linearly left to right, with the start and stop frequencies shown at the top corners. Because the transform yields roughly 450 usable points (resolution bandwidth = span / 450), the firmware fits those points across the 480 columns.
- **Vertical = level.** The `#REF` reference level sets the dB value at the bottom of the graticule, and `#SCALE` sets the dB range from bottom to top (10 to 80 dB). A bin’s dB value from the previous stage is placed between those two limits.

The exact bin-to-column step (how \~450 points are interpolated or decimated onto 480 pixels) and the vertical rounding are only partially traced.

## Averaging, peak hold, and the waterfall

Three options sit on top of the per-frame spectrum, each exposed by a command and a menu item:

- **Averaging** (`#AVG`, menu Rate/averaging). A time constant of 00 turns it off; 02 to 20 averages each bin over that many display-update periods, which smooths the noise floor so weak signals stand out. It is applied to the spectrum values before they are drawn.
- **Peak hold** (`#PKM`, menu Peak). When on, each column keeps the highest value it has reached, so intermittent signals leave a trace.
- **Waterfall** (`#DSM`, menu Waterfall / Wfall Avg / Wfall Clr / WfallMkrs). `#DSM1` splits the screen into spectrum plus waterfall. Each new spectrum line becomes a row of colored pixels, with the color set by amplitude through a color map, and the rows scroll downward over time. Wfall Avg smooths it, Wfall Clr picks the color map, and WfallMkrs carries the markers into the waterfall.

The display-mode, averaging, and peak behavior are confirmed from the command and menu handlers; the exact scroll-and-colorize routine for the waterfall is only partially traced.

## Method and open questions

This is static analysis of the 01.48 image in Ghidra (dsPIC33E), cross-checked against the Owner’s Manual. Nothing was run on hardware. Confidence is high on the I/Q acquisition path and the dB-conversion anchor, lower on the transform internals and the exact display mapping.

Still to confirm:

- [ ] The transform’s radix and window function — the size looks like \~1024 and it is inlined in `0x1728E` rather than a separate routine. A search of the firmware for window-coefficient tables found none, and a scan for the *defining float constants* of the common windows — Hamming (`0.54`/`0.46`), Blackman (`0.42`/`0.08`) and Blackman-Harris — found none of them either; only `0.5` and `1.0` are present. That rules those windows out: if a window is applied it is a **Hann** window (`0.5·(1−cos)`, computed per frame like the twiddles), but a plain **rectangular** window (no weighting) still cannot be fully ruled out without finding the per-sample multiply inside the monolith. The inner loop also mixes integer multiply (`mul.su`/`mul.uu`) with the float ops, which makes the radix hard to read off statically.
- [ ] The twiddle-factor table — there is none in program memory; the factors are computed on the fly (the `0x4DF6` guess is retracted)
- [ ] The sample rate, which depends on the codec’s clock (DCI `DCICON3` is left at zero)
- [ ] The magnitude formula and the role of the ±2848 float constant near `0x18128`
- [ ] The bin-to-column mapping that fits \~450 points onto 480 pixels
- [ ] The waterfall’s scroll-and-colorize routine and its color maps

## Sources

- PX3 firmware image `px3m0148.hex`, version 01.48
- Elecraft PX3 Owner’s Manual, E740229 (display size, resolution bandwidth, reference level)

---

*[← 1. Command & menu map](01-command-and-menu-map.md) · [3. Service mode →](03-service-mode.md) · [README](../README.md)*

> **Correction (2026-12-29 audit):** an earlier revision described the I/Q capture as
> "DMA-assisted" via "DMA control registers 0x0820/0x0822." That is a misidentification —
> 0x0820/0x0822 are **IEC0/IEC1 (interrupt-enable)** registers (0x0800 = IFS0, confirmed by
> the U1RX ISR clearing IFS0<11>). The per-frame code **masks interrupts** around the DCI
> acquisition; capture is **interrupt-driven** (DCI ISR 0x2A640 reads RXBUF0–3 directly).
> The dsPIC's DMA controller (0x0B00 block) is **disabled/unused** firmware-wide.
