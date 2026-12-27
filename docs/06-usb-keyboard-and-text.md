# PX3 firmware 01.48: USB, keyboard, and text

> Part of the [PX3 firmware reverse-engineering notes](../README.md). Static analysis of firmware **01.48**; **not verified on hardware**. See *Method and open questions* at the end for what is confirmed vs. still open.

## At a glance

```mermaid
flowchart LR
    SIG["Off-air signal"] --> KX3["KX3 decodes<br/>CW / RTTY / PSK31"]
    KX3 -->|"decoded text (serial)"| PX3["PX3 text window (display)"]
    KBD["USB keyboard"] --> HOST["External USB host controller"]
    MSD["USB memory stick"] --> HOST
    HOST -->|"keypresses"| PX3K["PX3 keyboard/text handling"]
    PX3K -->|"typed text"| KX3TX["KX3 transmits"]
    HOST -->|"FAT files by name"| PX3F["Config save/restore,<br/>screenshot, macros"]
```

## In short

The PX3’s text, keyboard, and USB features are a display-and-entry layer on top of the KX3, not a decoder of their own. The **KX3 demodulates CW, RTTY, and PSK31** and sends the decoded characters to the PX3 over the serial link; the PX3 shows them in a text window and, through a USB keyboard, sends typed text back to the KX3 to transmit. The physical **USB port — keyboard and memory stick — is run by an external host controller**; the dsPIC’s own USB module is not used at all. Layered on top are 50 message memories, 50 macros, a beacon mode, and USB mass-storage save/restore and screen capture. This write-up covers that subsystem and closes with an inventory of every native PX3 feature and where it is documented across the set.

## Text decode and display

The decoding does not happen in the PX3. The Owner’s Manual is explicit: to decode text you “set up the KX3 to decode the signal as described in your KX3 Owner’s Manual,” and the PX3 simply opens a text window and shows what arrives. The firmware backs this up — nothing a decoder needs is present in the image:

- No Baudot/ITA2 table (RTTY), no PSK31 varicode table, no Morse pattern table.
- No decode-mode strings (“CW”/“RTTY”/“PSK31” as modes) and no RTTY idle patterns (“RYRY”, “CQ CQ”).

What the PX3 *does* have is the display side: `Text Display ON/OFF`, `Set text decode font`, `Auto text mode by mode`, and three text font sizes (5×7, 7×11, 9×14) independent of the spectrum font. Received text fills the upper part of the text window; typed text goes below it. `TxtAuto` switches the PX3 into text mode automatically whenever the KX3 is set to CW or a data mode.

So the “native CW/RTTY/PSK31 decode” feature is really **KX3 decode + PX3 display**, carried over the PX3–KX3 serial link. (The one piece not yet traced is the exact byte stream on that link that fills the text buffer; it is received on the KX3-facing UART, not computed from the I/Q.)

## The USB port and mass storage

The single KEYBD jack takes either a USB keyboard or a USB mass-storage device (MSD). The firmware shows **no `0x05xx` USB-OTG register accesses anywhere** — the dsPIC’s built-in USB module is unused — and there is **no FAT filesystem code** in the image either, yet files are opened by name (`px3macro.txt`, config save/restore, export/import). That combination means an **external USB host controller** handles the electrical USB *and* the FAT32 filesystem, exchanging high-level “open this file” / “here is a keypress” messages with the dsPIC over one of its serial buses. When a device is recognized the PX3 shows **K** (keyboard) or **M** (mass storage) near the right edge of the spectrum.

The mass-storage functions, all under the MSD menu, are:

| Function | Menu item | Output |
| --- | --- | --- |
| Save configuration | `ConfgSave` | config file on the stick |
| Restore configuration | `ConfgRstr` | reads it back |
| Screen capture | `ScrnShot` | a `.bmp` of the 480×272 screen |
| Export macros + messages | `XportMacr` | a file |
| Import macros + messages | `ImportMacr` | reads it back |

File timestamps come from a **software calendar clock** (confirmed by disassembly — it
is **not** the dsPIC's hardware RTCC, which is never touched, and there is no external
RTC chip). It is kept in two forms:

- Six human-readable fields in RAM — year `0x564C`, month `0x564E`, day `0x5650`, hour
  `0x5652`, minute `0x5654`, second `0x5656`.
- A **FAT/DOS-packed** copy at `0x7008` (date) and `0x700A` (time), plus a fine-resolution
  byte at `0x7012`. The commit routine `0x19F48` packs the fields into FAT format
  (`(year−1980)<<9 | month<<5 | day`; `hour<<11 | min<<5 | sec/2`), which is exactly the
  format used to timestamp files on the USB stick.

`MSD menu → Set Clock` (handler `0x119CC`) edits the six fields; a tick routine
(`0x2CBF6`) advances them with full rollover, driven off a general-purpose timer
(`0x0114/0x0116`) and polled from the main loop rather than a dedicated 1 Hz interrupt.
The six fields are **EEPROM-backed** (parameter-map offsets `0x322–0x32D`) and reloaded
at config-restore, so the clock **does persist across power-off** — it resumes from its
last saved value. But nothing ticks while the unit is off (no battery-backed RTC), so it
comes back **behind real time by roughly the power-off duration** rather than resetting.
The MSD must be FAT32.
Firmware itself can also be loaded from the stick — that path is the boot loader
(separate write-up).

## Keyboard operation

The keyboard drives text entry, message/macro recall, and a set of control shortcuts. Typed text appears in the lower part of the text window and, by default, Enter starts transmission (configurable to Ctrl-T/Ctrl-R or any-key via `KbTxMode`). Esc stops immediately.

The control shortcuts:

| Keys | Action |
| --- | --- |
| Ctrl-Alt-T | Open text-message entry/edit |
| Ctrl-Alt-M | Enter macro entry |
| Ctrl-Alt-B | Start beacon |
| Ctrl-H | Open the help screen |
| Ctrl-F | Copy the current KX3 frequency into a macro |
| Ctrl-C | Clear sent and received text |
| Ctrl-T / Ctrl-R | Start / stop transmit (when selected) |
| Insert / Ctrl-Insert | Open / send the scratchpad |
| Esc | Stop transmit, return KX3 to receive |

**Message memories:** up to 50 messages of up to 95 characters, non-volatile. **Macros:** up to 50 separate from the messages, each recallable by an assigned key or assigned to a front-panel FN key (memories 1–8). A macro is a command string where each command ends in `;` and each PX3 command starts with `#` (e.g. `FA00014010000;MD3;#SPN000100;#FXT1;`).

**Beacon mode** re-sends a chosen message memory at a set interval (`BcnIntvl`, seconds). **Embedded commands** in a message: `\c` auto-incrementing QSO counter (with an optional digit count), `\s` insert the scratchpad, `|` return to receive immediately at the end, and `\r` `\n` `\b` for CR, LF, and a bell. Messages and macros are stored in the non-volatile parameter block and travel with Save/Restore and Export/Import.

## The processor and its interfaces

One Microchip **dsPIC33EP512MU810** runs everything, and the manual’s Theory of Operation matches what the register map shows: the “circuitry” in the block diagram is software, and the chip is also the system controller (it recomputes the ADC decimation rate and clock on every span change). The peripherals it actually uses:

| Interface | Registers | Use |
| --- | --- | --- |
| UART1, UART2 | `0x0220`, `0x0230` | the two RS232 ports — computer (PC) and KX3 |
| DCI (codec) | `0x0280`+ | I/Q sample input from the audio codec/ADC |
| I2C1 | `0x0200`–`0x0202` | the config EEPROM (device `0x50`) |
| SPI1, SPI2 | `0x0240`+, `0x0260`+ | two SPI buses (display controller and the option/USB path) |
| GPIO (ports) | `0x0E12`, `0x0E50`–`0x0E66` | front-panel switches and the LCD control lines |
| USB OTG | `0x05xx` | **unused** — the USB port is external |

The PX3–KX3 link is one of the UARTs, running a PX3-specific protocol so the display stays in step with the transceiver; the computer’s traffic is passed transparently through the PX3 to the KX3. The manual notes SPI and I2C are also brought out on a 40-pin connector “for future option modules,” so one SPI driving an external USB host controller fits that same auxiliary-bus arrangement — though which SPI carries the USB controller versus the LCD I have not pinned from firmware alone.

## Native feature inventory and coverage

Reading the full Owner’s Manual, these are the PX3’s native features and where each is documented across the set. “Not yet traced” marks real features that no write-up has analysed in the firmware yet — the candidates for future work.

| Feature | Documented in |
| --- | --- |
| Spectrum display and the frequency transform | Spectrum processing |
| Waterfall, averaging, peak hold | Spectrum processing |
| Reference, scale, span, center controls | Spectrum processing + Command and menu map |
| Serial command set (`#...`) | Command and menu map |
| Menu system (48 items, 39 + 9 tech) | Command and menu map (list in Stored settings) |
| Stored settings / config EEPROM | Stored settings |
| Service / tech mode and its 9 items | Service mode |
| Firmware update and the boot loader | The boot loader |
| Configuration reset at power-on | Service mode / Stored settings |
| Text decode display (KX3 decodes) | This write-up |
| USB keyboard, messages, macros, beacon, scratchpad | This write-up |
| USB mass storage + real-time clock | This write-up |
| Processor and interface map | This write-up |
| Markers (A/B) & cursors | Traced — markers stored as **frequencies** (Marker A at `0x54CA/0x54CE`), EEPROM-backed; "MKR zero" (`0x1060A`) loads the current freq; cursor on/off `0x524E`, waterfall markers `0x5300`. Pixel-drawing is in the display routine (bench-tier). |
| Fixed-tune mode | Not yet traced |
| Noise blanker | Partially traced — per-band EEPROM-backed setting (handlers `0x10728`/`0x10770`); signal-domain blanking still bench-tier |
| Opposite-sideband nulling & calibrator | Traced — OSB per-band I/Q null (`0x26CD6`, runs per-frame before the transform); calibrator toggles flag `0x5454` and switches a hardware control bit via `0x2BA0C` (not a software tone) |
| Transverter gain / invert (XV) | Not yet traced |
| Power-switch jumper, power-on behavior | Manual only (hardware jumper) |

## Method and open questions

Static analysis of the 01.48 image in Ghidra (dsPIC33E), read against the full PX3 Owner’s Manual (Rev A9) and cross-checked with the other write-ups. Nothing was run on hardware. Firm: the absence of any decoder, the unused USB module, the peripheral map, and the keyboard/text/MSD feature set from the manual and the menu/string evidence. Softer: the exact external-bus topology and the KX3 link format.

Still to confirm:

- The byte stream on the PX3–KX3 link that fills the received-text window — confirms the decode-in-KX3 conclusion directly.
- Which SPI bus carries the external USB host controller, and the identity of that controller.
- The genuinely still-open items: fixed-tune mode, the noise blanker’s signal-domain step (its per-band setting is traced), the cursor/marker *pixel-drawing* (storage and control are traced), the FFT window/radix, and transverter handling.

Most of these are reachable statically; the KX3 link format is the one that a short serial capture on connected hardware would settle fastest.

---

*[← 5. Boot loader & update](05-boot-loader-and-update.md) · [7. Modding guide →](07-modding-guide.md) · [README](../README.md)*
