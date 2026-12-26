# PX3 firmware: the boot loader and firmware update

> Part of the [PX3 firmware reverse-engineering notes](../README.md). Static analysis of firmware **01.48**; **not verified on hardware**. See *Method and open questions* at the end for what is confirmed vs. still open.

## At a glance

```mermaid
flowchart TD
    PO["Power on"] --> RV["Reset vector → application @ 0x210"]
    RV --> APP["Application 01.48 runs"]
    APP -->|"Boot load (0x2CD2A):<br/>bclr 0x08C2,#15; reset"| RESET["Reset"]
    APP -.->|"PWR held >20 s"| LDR
    RESET --> LDR["Boot loader v01.17 @ 0x7FC000"]
    LDR -->|"no download"| RUN["Run app:<br/>bclr 0x08C2,#15; goto 0x210"]
    LDR -->|"D: download over UART2"| RX["Receive image + flash write<br/>NVMKEY 0x072E unlock"]
    RX --> CK{"CHECKSUM TEST<br/>additive sum 0x0–0x557FE"}
    CK -->|pass| FIN["FINISHED"] --> RUN
    CK -->|fail| FAIL["FAILED CHECKSUM"]
    RUN --> APP
```

## In short

The PX3 carries a separate boot loader, **version 01.17** (its banner reads “PX3 BOOT LOADER”, Copyright 2014–15 Elecraft), distinct from the 01.48 application firmware the other write-ups cover. The boot loader’s job is firmware update: it receives a new image over the serial port, checks it against a checksum, and writes it into program flash. It is reached from the running application by way of a flag in reset-surviving RAM and a processor reset; the loader then waits for a download instead of starting the radio. A second, rarer path, **Boot fix**, reprograms the boot block itself. The loader also reports why the last reset happened (watchdog, brown-out, illegal opcode, and so on), which is what you see if the radio ever drops into it unexpectedly.

This corrects a first-pass note in my earlier analysis: the boot loader is real and its version *is* 01.17 — that string lives inside the loader’s own region, not the application’s.

## What the boot loader is

The image contains two independent programs. The application (01.48) occupies the low program flash and starts at the reset vector; the boot loader occupies a protected region at the top of the image and is a self-contained program of roughly 2.5K instruction words. It has its own banner, its own command parser, and its own copies of the flash-write primitives — it does not call into the application, which makes sense, because its reason for existing is to be able to run while the application flash is being erased and rewritten.

Strings recovered from the loader region establish what it is and what it handles:

- `PX3 BOOT LOADER` and `01.17` — identity and version
- `Copyright 2014-15 Elecraft Inc.` — authorship
- `DOWNLOAD FIRMWARE`, `READY FOR DOWNLOAD`, `DOWNLOADING FIRMWARE`, `CHECKSUM TEST`, `FAILED CHECKSUM`, `FINISHED` — the update flow
- `TRAP CONFLICT`, `ILLEGAL OPCODE`, `CONFIG BIT MISMATCH`, `WATCHDOG TIMEOUT`, `POWER BROWN-OUT` — reset-cause reporting

That last group is worth noting: on a trap or watchdog reset the loader can take control and name the fault, rather than the radio silently restarting. It is the component you are talking to whenever the PX3 shows a boot-loader screen instead of coming up normally.

## Getting into the loader

The application’s reset vector points at the application, not the loader, so a plain power-on runs the radio normally — the loader runs only when control is deliberately handed to it. The disassembly also settles the addressing question the first draft left open: the loader lives in the dsPIC33E’s **auxiliary program flash at `0x7FC000`** and executes there. Its internal calls resolve cleanly at that base, and it contains an explicit `goto 0x000210` into the application.

The two programs coordinate through one bit of RAM that a reset does not clear — bit 15 of the word at `0x08C2`:

1. **Loader → application.** To hand control back, the loader clears the flag and jumps straight in: `bclr 0x08C2,#15` then `goto 0x000210`. It also has a `bclr 0x08C2,#15; reset` variant.
2. **Application → loader.** The application touches the same flag during start-up — `bset 0x08C2,#15` early in its boot sequence, then `bclr` once it is running — and has a handler at `0x2CD2A` that clears it and resets.

What I have **not** pinned down is the polarity and trigger: which flag state, tested where in early start-up, actually routes a fresh reset into the loader instead of the application. The cleared state clearly goes with *running the application* — both programs clear the flag on the way into the app — so the first draft’s wording, that a cleared flag selects the loader, was backwards and I’ve dropped it. `0x08C2` is referenced in only a handful of places, so one focused pass over the application’s reset path should settle it.

The Owner’s Manual also gives a front-panel route, and it is a *separate* mechanism from the flag coordination above: holding **PWR for more than 20 seconds** brings up the PX3 BOOT LOADER screen (Owner’s Manual, *Power On/Off Issues*), and cycling power returns to normal. So an over-long PWR hold is the ordinary way a user lands in the loader. The PX3’s other power-on key combinations — LABELS held with PWR for a configuration reset, and a service-mode switch — are unrelated functions, covered in the service-mode write-up.

There is also an *involuntary* way in: on a trap, watchdog, or brown-out reset the loader can take control and name the fault — those are the reset-cause strings — rather than the radio restarting silently. That is why an unexpected fault can leave the PX3 sitting at the boot-loader screen.

## The download and flash-write flow

Once in the loader, firmware arrives over the serial port — the same PC/computer link the application uses for CAT. The loader has a compact single-character command set; the characters present in its region are:

```
= D E c g j r s v ?
```

The commands resolve cleanly from the dispatch — a `bra W0` at `0x7FDB3A` indexed by `char − 0x3D`, bounds-checked to the range ending at `v`:

| Cmd | Meaning |
| --- | --- |
| `=` | Identify — print the loader’s ID banner |
| `v` | Version — print the version string |
| `?` | Help — print the command list |
| `D` | Begin download (echoes `D`; replies `N` if not in the right state) |
| `E` | Erase / enter program state (echoes `A`; `N` if not ready) |
| `c` | Checksum — compute and report the firmware checksum |
| `g` | Report the saved reset cause |
| `s` | Report a 16-bit status word (register `0x0644`) |
| `j` | Jump to the application (`goto 0x000210`) |
| `r` | Reset the processor (reboot) |

Replies are single characters: `A` = ACK, `N` = NAK. So the loader speaks a simple line-at-a-time, acknowledge-each-step protocol rather than a block protocol like XMODEM.

The update itself runs as a straight sequence, matching the recovered status strings:

1. **Enter download.** The loader prints `DOWNLOAD FIRMWARE` / `READY FOR DOWNLOAD` and waits for the host to start sending.
2. **Receive and program.** As the image streams in (`DOWNLOADING FIRMWARE`), the loader writes it into program flash. Flash programming on this part is done with table-write instructions under the NVM unlock sequence — the loader region contains the characteristic `0x55` / `0xAA` key writes and a cluster of table read/write instructions, which is exactly the dsPIC flash-programming idiom.
3. **Verify.** After the transfer it runs a `CHECKSUM TEST` over what was written.
4. **Finish or fail.** A good checksum prints `FINISHED`; a bad one prints `FAILED CHECKSUM`, so a corrupted or interrupted download is caught before the radio tries to run it.

Reading the write routines directly: received bytes are loaded into the flash write latches with `tblwtl` / `tblwth`, a full row at a time; the write is unlocked by writing `0x55` then `0xAA` to **NVMKEY (`0x072E`)** and committed by setting bit 15 (WR) of **NVMCON (`0x0728`)**, with the target address in `0x072A` / `0x072C`. One NVMCON operation code erases, another (`0x4002`) programs a row — the standard dsPIC33E self-programming sequence. The download arrives over **UART2**: the receive routine at `0x7FDE0E` polls `U2STA` (`0x0232`), clears overruns, and reads each byte from `U2RXREG` (`0x0236`), blinking an activity line on `LATA` while it waits. The `CHECKSUM TEST` is a plain 32-bit **additive sum** over the application region (`0x0`–`0x557FE`), read back from program flash with `tblrd` — a summed checksum, not a CRC. There is \*\*no cryptographic signature\*\* on the image: no hash (SHA/MD5), cipher, public key, or signature block exists anywhere in the loader or the application. The checksum therefore verifies integrity — a clean, complete transfer — but not authenticity, so any image carrying a matching additive sum would be accepted. This is an open, user-flashable design, not signed boot.

## Boot fix: reprogramming the boot block

The loader updates the application; the application, in turn, can update the *loader*. That is the **Boot fix** service item (handler at `0x2C220`), and it is the riskier of the two operations because it rewrites the very code that performs updates.

Boot fix carries its own copy of the boot-block image and drives a flash erase/write sequence over the boot region through a small set of flash primitives (around `0x2C07C`, `0x2C10A`, `0x2C128`, `0x2C160`, `0x2C1EC`). Two result strings mark its outcome:

- `BOOTBLOCK UPDATE SUCCESS` — the boot block was rewritten and verified
- `ERROR UPDATING BOOTBLOCK` — the operation failed

The Owner’s Manual presents this as “Reprogram bootrom” and treats it as a recovery/maintenance step, not something done in normal use. The failure mode is the obvious one: an interruption part-way through replacing the boot block can leave the radio unable to update itself. That is presumably why it is a distinct, rarely-used service item rather than part of the routine firmware-update path.

## Method, confidence, and open questions

**How this was established.** Static analysis of the 01.48 image, now including a dedicated disassembly pass over the loader region (34 functions recovered at base `0x7FC000`). That means the loader’s flash-write and hand-off code was read directly, not merely inferred from strings. The command *dispatch*, by contrast, is a computed jump the decompiler could not fully trace, so the per-letter command meanings remain inferred. The radio was not connected, so nothing here was confirmed by actually driving the loader.

**Solid:** the loader is a separate 01.17 component executing from auxiliary flash at `0x7FC000`; its identity, version and authorship; the download→checksum→finish flow and its status strings; the flash-write sequence (`tblwt` latches, NVMKEY `0x072E` `0x55`/`0xAA` unlock, NVMCON `0x0728` WR); its use of UART2; the explicit `goto 0x000210` by which it launches the application; and Boot fix with its success/error strings.

**Not yet confirmed, worth a later pass:**

- The exact `0x08C2` flag polarity and the start-up test that routes a reset into the loader versus the application — the loader→app direction is confirmed, the app→loader trigger is not.
- The per-record byte layout of a download stream: how many data bytes travel per flash row and how the target address is carried between records. The command set, the ACK/NAK handshake, and the checksum are now known; only the record framing inside a `D` transfer is unconfirmed.

The command set and the ACK/NAK handshake now read directly off the dispatch at `0x7FDB3A`, and the serial port is confirmed as UART2 through the receive routine at `0x7FDE0E`. (`0x7FC6A6`, which I earlier flagged as a helper to trace, turns out to be the loader’s LCD/graphics routine, not the receiver.) The one piece left is the per-record layout of a download — how each flash row’s worth of data and its address are framed on the wire. That is the kind of detail a single captured update over the serial port would settle immediately.

---

*[← 4. Stored settings](04-stored-settings.md) · [6. USB, keyboard & text →](06-usb-keyboard-and-text.md) · [README](../README.md)*
