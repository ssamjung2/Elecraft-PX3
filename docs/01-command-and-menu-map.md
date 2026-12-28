# PX3 firmware 01.48: command and menu map

> Part of the [PX3 technical analysis](../README.md). Static analysis of firmware **01.48**; **not verified on hardware**. See *Method and open questions* at the end for what is confirmed vs. still open.

## At a glance

```mermaid
flowchart TD
    IN["Serial command in"] --> Q{"Prefix?"}
    Q -->|"#... (PX3)"| PX["PX3 handles it<br/>dispatcher 0x1467E"]
    Q -->|"^... (KXPA100)"| AMP["Pass through to the amplifier"]
    Q -->|"other (KX3)"| KX["Pass through to the KX3"]
    PX -.->|some map to| MENU["Menu items<br/>(menu table 0x28335)"]
```

PX3 firmware 01.48 contains 50 serial commands and 70 menu items. Three commands and ten menu items appear in neither the PX3 Programmer’s Reference (Rev. A6) nor the menu tables in the Owner’s Manual.

Addresses are dsPIC33E program-memory addresses, as shown in Ghidra with the `dsPIC33E:LE:24:default` processor setting. A command’s address is where the firmware compares the incoming text with that command name. A menu item’s address is the start of the function that runs when it is selected.

All of this comes from reading the code. Nothing here has been tested on a PX3.

## Documented serial commands

All 41 commands that the Programmer’s Reference describes are present in the firmware. One function, starting at `0x1467E`, handles them all. Every command ends with a semicolon except `=`. Access and data formats below are from the reference.

| Command | Function | Access | Data | Address |
| --- | --- | --- | --- | --- |
| `=` | Product ID | GET | Replies `PX3`, or `px3` from the boot loader | `0x146BC` |
| `#AVG` | Averaging time | GET/SET | 00 off, 02–20 | `0x147E4` |
| `#BCI` | Beacon interval | GET/SET | 1–3600 s | `0x148BE` |
| `#BCL` | Beacon message location | GET/SET | 1–50 | `0x14944` |
| `#BCN` | Beacon mode | GET/SET | 1 on, 2 off | `0x149C0` |
| `#BMP` | Upload screen bitmap | GET | 131,638 bytes + 2-byte checksum | `0x14A3E` |
| `BR` | PC port baud rate | SET | 0–3 = 4800, 9600, 19200, 38400 | `0x14738` |
| `#BR` | PC port baud rate | SET | Same as `BR` | `0x1474C` |
| `#CAL` | Calibration signal | GET/SET | 0 off, 1 on | `0x14A5A` |
| `#CTF` | Center frequency | GET/SET | Sign + 11 digits, Hz | `0x14AC8` |
| `#DSM` | Display mode | GET/SET | 0 spectrum, 1 spectrum + waterfall | `0x14B9E` |
| `#FNL` | Function key label | GET | Key 1–8 | `0x14C20` |
| `#FNX` | Run function key | SET | Key 1–8 | `0x14CBC` |
| `#FXA` | Fixed-tune auto-adjust | GET/SET | 0 full, 1 half, 2 slide, 3 static | `0x15110` |
| `#FXT` | Fixed or tracking | GET/SET | 0 tracking, 1 fixed | `0x1519A` |
| `#LBL` | Key labels | GET/SET | 0 off, 1 on, 2 text decode | `0x15236` |
| `#MAA` | Marker A adjust | SET | Sign, optional step 0–9 | `0x152EA` |
| `#MBA` | Marker B adjust | SET | Sign, optional step 0–9 | `0x153CE` |
| `#MFA` | Marker A frequency | GET/SET | Sign + 11 digits, Hz | `0x154B8` |
| `#MFB` | Marker B frequency | GET/SET | Sign + 11 digits, Hz | `0x155C4` |
| `#MKA` | Marker A on/off | GET/SET | 0 off, 1 on | `0x156D0` |
| `#MKB` | Marker B on/off | GET/SET | 0 off, 1 on | `0x15758` |
| `#MSS` | Save screenshot to USB stick | SET | None | `0x157FC` |
| `#NB` | Noise blanker | GET/SET | 0 off, 1 on | `0x158C4` |
| `#NBL` | Noise blanker level | GET/SET | 1–15 | `0x15816` |
| `#OSBA` | Opposite-sideband amplitude | GET/SET | −9999 to +9999, per band | `0x15A1C` |
| `#OSBP` | Opposite-sideband phase | GET/SET | −450 to +450 (tenths), per band | `0x1594C` |
| `#PKM` | Peak mode | GET/SET | 0 off, 1 on | `0x15AB0` |
| `#PS` | Power status | GET/SET | 1 on; `#PS0` turns the PX3 off | `0x15B38` |
| `#PT` | Pass-through | SET | None; ends 20 s after last activity | `0x15B80` |
| `#QSY` | Move VFO to active marker | SET | 1 QSY, 0 undo | `0x15BDC` |
| `#RCF` | Relative center frequency | GET/SET | Sign + 6 digits, Hz | `0x15C98` |
| `#REF` | Reference level | GET/SET | −170 to +010 dBm | `0x15D88` |
| `#RST` | Restart the PX3 | SET | None | `0x15E34` |
| `#RVM` | Firmware revision | GET | Replies `#RVM01.48;` | `0x15E4E` |
| `#SCL` | Scale | GET/SET | 010–080 dB | `0x15E68` |
| `#SPN` | Span | GET/SET | 000020–002000, in 100 Hz units | `0x15F0E` |
| `#TXH` | Text transmit hang time | GET/SET | 00000–90000 ms | `0x1601A` |
| `#TXM` | Text transmit mode | GET/SET | 00 Enter, 01 ^R/^T, 02 any key, 03 space | `0x16090` |
| `#USB` | Keyboard connected | GET | 1 yes, 2 no | `0x16106` |
| `#VFB` | VFO B cursor | GET/SET | 0 off, 1 on | `0x16144` |

## Internal and undocumented commands

Nine more commands are handled by the same function. The reference lists six as “Internal use only” and does not mention the other three.

**Avoid `#EW`, `#EXW` and `#LDM` on a working PX3.** The first two appear to write directly to stored settings, and the third starts a firmware load.

| Command | In the reference | What the code shows | Address |
| --- | --- | --- | --- |
| `#ER` | Internal | Appears to read stored settings by address | `0x14D32` |
| `#EXR` | Internal | Same read routine as `#ER` (`0x23A96`), extended form | `0x14EBE` |
| `#EW` | Internal | Appears to write stored settings by address | `0x14DE0` |
| `#EXW` | Internal | Same write routine as `#EW` (`0x23B92`), extended form | `0x14FCC` |
| `#KBMP` | Internal | Calls the same bitmap routine as `#BMP` (`0x161E8`) | `0x1521A` |
| `#LDM` | Listed as `#LD`, internal | Calls the same function as the Boot load menu item (`0x2CD2A`) | `0x152D0` |
| `#MSD` | No | Calls a routine with the pattern `*.*`; appears to list files on the USB stick | `0x157E0` |
| `#SERTST` | No | Adds one to a counter; probably used by the SerialTst menu item | `0x161D0` |
| `#TT` | No | Recognized, but no action found | `0x16006` |

## Menu map

The firmware stores 39 main menu items, 16 text menu items, 6 MSD menu items and 9 service items. Names and descriptions are the ones the PX3 displays.

### Main menu

| Item | Firmware description | Address |
| --- | --- | --- |
| Cal Sig | Enable/Disable calibrator | `0x1030E` |
| CenterEn | No CENTER in tracking mode | `0x1085A` |
| Cursors | VFO cursor type | `0x1089A` |
| DispTest | Show a test pattern | `0x1292A` |
| FixMode | Fix-tune auto-adjust mode | `0x10906` |
| FixTrack | Toggle Fixed/Tracking mode | `0x10976` |
| Font | Set display font size | `0x104A6` |
| FN Erase | Reset a FN key | In menu code |
| Freeze | Freeze the display | `0x1055A` |
| FW Rev | Firmware version 01.48 | In menu code |
| Knob Tap | Assign knob tap to FN key | `0x10A22` |
| Knob Hold | Assign knob hold to FN key | `0x10A24` |
| LCD Brt | Set display brightness | `0x1028A` |
| LCD Test | Set display to all white | `0x1272E` |
| Lvl Lines | Amplitude level line type | `0x10576` |
| Lvl Mode | Ref Lvl scale display mode | `0x105BE` |
| MKRA zero | Set MKR A to center freq | `0x1060A` |
| MKRB zero | Set MKR B to center freq | `0x1062A` |
| MSD menu | USB memory stick menu | `0x11232` |
| NB En | Turn noise blanker on/off | `0x10728` |
| NB Level | Set noise blanker level | `0x10770` |
| OSB Ampl | Adjust I/Q ampl balance | `0x1064A` |
| OSB Phaz | Adjust I/Q phase balance | `0x106B2` |
| Peak | Toggle spectrum peak hold | `0x1084C` |
| Rate | Set the refresh rate (ms) | `0x10348` |
| Reset | Power-on reset of the PX3 | `0x10A26` |
| RS232 | Host serial port baud rate | `0x103C0` |
| SpanScale | SPAN change re-scale mode | `0x10436` |
| Span Set | Assign the span to FN1-FN8 | In menu code |
| Step Span | Turn stepped span on/off | `0x10A2A` |
| SW Test | Test switches and encoder | `0x12918` |
| Text menu | Text/Keyboard setup menu | `0x10D88` |
| VFO B | Turn VFO B cursor on/off | `0x1144C` |
| Waterfall | Height of waterfall window | `0x114DC` |
| Wfall Avg | Waterfall averaging on/off | `0x11650` |
| Wfall Clr | Waterfall color map | `0x116B8` |
| WfallMkrs | Waterfall markers on/off | `0x1171C` |
| XV Gain | Calibrate transverter gain | `0x12550` |
| XV Invert | Invert transvrter spectrum | `0x125E6` |

FN Erase, FW Rev and Span Set have no function of their own. The general menu code around `0x12AEE` checks for them by name.

### Text menu

| Item | Firmware description | Address |
| --- | --- | --- |
| BconIntvl | Beacon interval in secs | `0x1107C` |
| Bcon Mem# | Memory # beacon mode uses | `0x110EC` |
| KybTxMode | Keyboard Tx mode | `0x1100C` |
| KybTxHang | Keyboard VOX hang in ms | `0x10F9C` |
| Msg Cntr | Set msg \\c counter value | `0x1113C` |
| Macro 1 | Execute keyboard macro 1 | `0x111A8` |
| Macro 2 | Execute keyboard macro 2 | `0x111B4` |
| Macro 3 | Execute keyboard macro 3 | `0x111C0` |
| Macro 4 | Execute keyboard macro 4 | `0x111CC` |
| Macro 5 | Execute keyboard macro 5 | `0x111D8` |
| Macro 6 | Execute keyboard macro 6 | `0x111E4` |
| Macro 7 | Execute keyboard macro 7 | `0x111F0` |
| Macro 8 | Execute keyboard macro 8 | `0x111FC` |
| TxtAuto | Text auto on-off by mode | `0x10E28` |
| Txt Enb | Turn Text mode on/off | `0x10E72` |
| Txt Font | Set text decode font | `0x10ECA` |

### MSD menu

| Item | Firmware description | Address |
| --- | --- | --- |
| ConfgSave | Save system configuration | `0x112A6` |
| ConfgRstr | Restore system config | `0x11312` |
| Scrn Shot | Save bmp screen shot | `0x1137E` |
| XportMacr | Export macros | `0x113CC` |
| ImprtMacr | Import macros | `0x1140C` |
| Set Clock | Set real time clock | `0x119CC` |

## Service menu items

Nine items stored after the main menu are missing from the manual’s menu tables. They are probably hidden until tech mode is on, because the firmware contains the message “TECH MODE ENABLED”. How to turn that mode on has not been traced.

**Do not run the items marked High on a working PX3 without a saved configuration and a recovery plan.** The risk ratings are judgments based on the firmware’s own descriptions.

| Item | Firmware description | Risk | Address |
| --- | --- | --- | --- |
| Boot fix | Reprogram bootrom | High: rewrites the boot code | `0x2C266` |
| Boot load | Load new PX3 firmware | High: starts a firmware load | `0x2CD2A` |
| ParmErase | Erase PX3 parameter block | High: erases stored settings | `0x12F3A` |
| Gain Init | Initialize gain per band | High: resets gain calibration | `0x12EE8` |
| OSB Init | Initialize OSB parameters | High: resets sideband nulling | `0x12EC2` |
| Lvl Cal | Calibrate amplitude level | Medium: changes level calibration | `0x1193E` |
| ClrMacros | Clear all Macros/Text Msgs | Medium: deletes macros and messages | `0x11208` |
| KXPA100 | Turn amplifier on/off | Medium: switches a connected amplifier | `0x12E88` |
| SerialTst | connect PC to Xvr together | Low: serial port test | `0x12F0E` |

LCD Test, in the main menu group, is also missing from the manual. It only turns the display white.

## Macro file

A macro is a sequence of commands that runs in order from one key press, such as changing the frequency and then the operating mode. XportMacr and ImprtMacr save and load the macros on a USB stick as `px3macro.txt`, using one line per macro or text message:

```
number,key code,contents
1,0000003A,FA00014010000;MD3;#SPN000100;#FXT1;
```

This example assigns macro 1 to the F1 key. It uses the sample macro from the Owner’s Manual:

| Command | Goes to | Effect |
| --- | --- | --- |
| `FA00014010000;` | KX3 | Set VFO A to 14.010 MHz |
| `MD3;` | KX3 | Switch to CW |
| `#SPN000100;` | PX3 | Set span to 10 kHz |
| `#FXT1;` | PX3 | Switch to fixed-tune mode |

- **Command prefix:** PX3 commands start with `#`, and KX3 commands do not. Each one ends with a semicolon.
- **Numbers:** 1–50 are macros, and 51–100 are text messages. Importing a number that is already in use overwrites it.
- **Length:** each macro or message can hold up to 94 characters.
- **Code:** export is at `0x29302` and import is at `0x29386`.

## Common KX3 commands for macros

A macro line mixes KX3 and PX3 commands. KX3 commands have no `#` prefix and control the radio. The PX3 handles its own commands and passes everything else straight to the KX3, so KX3 and KXPA100 commands reach the radio unchanged. The ones below are the subset most useful in macros. They come from the shared K3/K3S/KX3/KX2 command set, and the KX3 accepts all K3 commands. Every command ends with a semicolon. See the [K3/KX3 command reference](https://radiolabme.github.io/elecraft-docs/reference/k3-commands/) for the full set.

| Command | Access | Data | Effect |
| --- | --- | --- | --- |
| `FA` | GET/SET | 11-digit Hz | Set VFO A frequency. `FA00014060000;` = 14.060 MHz |
| `FB` | GET/SET | 11-digit Hz | Set VFO B frequency |
| `MD` | GET/SET | 1 digit | Mode (see codes below). `MD$n;` sets VFO B |
| `BN` | GET/SET | 2 digits | Band: 00=160m, 01=80m, 03=40m, 05=20m, 09=10m, 10=6m. Allow 300 ms after |
| `PC` | GET/SET | 3 digits | Power in watts. KX3 is 000–012 on 80–20m, 000–015 on 160/15–6m |
| `RT` | GET/SET | 0 or 1 | RIT off or on |
| `XT` | GET/SET | 0 or 1 | XIT off or on |
| `RO` | GET/SET | sign + 4 digits | RIT/XIT offset, `ROsnnnn;`, 0000–9999 Hz |
| `RC` | SET | none | Clear the RIT/XIT offset to zero |
| `BW` | GET/SET | 4 digits | Filter bandwidth in 10 Hz units. `BW$` targets the sub receiver |
| `FT` | GET/SET | 0 or 1 | TX VFO: 0=A, 1=B. `FT1;` enters split |
| `FR` | GET/SET | 0 or 1 | RX VFO. Any `FR` set cancels split; `FR0;` is the standard cancel |
| `TX` | SET | none | Enter transmit. Cancel with `RX;` |
| `RX` | SET | none | Return to receive |
| `SWT` / `SWH` | SET | 2 digits | Emulate a front-panel key tap (`SWT`) or hold (`SWH`), code from the KX3 switch table |

**Mode codes for `MD`:** 1=LSB, 2=USB, 3=CW, 4=FM, 5=AM, 6=DATA, 7=CW-REV, 9=DATA-REV.

When entering a macro on the keyboard, pressing Ctrl-F inserts the KX3’s current frequency as an `FA` command, including any RIT offset.

**Verification and one caution.** The KX3 command formats above are verified against the Elecraft K3S/K3/KX3/KX2 Programmer’s Reference, Rev. G5. For `SWT`/`SWH`, the switch codes differ between the K3 and the KX3, so use the KX3 switch table, not the K3 examples in that reference.

## KXPA100 amplifier commands

If you run the KXPA100 amplifier, it has its own command set. These commands begin with a caret (`^`); the KX3 forwards any `^` command to the amplifier and handles the rest itself, so they can appear in a macro like any other command. Each ends with a semicolon, and leading zeros are required. Most commands report readings (GET only); the action commands below are the ones useful in a macro. Items marked “ATU required” need the optional KXAT100 antenna tuner.

| Command | Access | Data | Effect |
| --- | --- | --- | --- |
| `^OP` | GET/SET | 0 or 1 | Standby (`^OP0;`) or operate (`^OP1;`); controls the PA bypass relay |
| `^MD` | GET/SET | B, M, or A | ATU mode: `^MDB;` bypass, `^MDM;` manual, `^MDA;` automatic (ATU required) |
| `^FT` | SET | none | Start a full search tune (ATU required). Distinct from the KX3 `FT` |
| `^MT` | SET | none or 5-digit kHz | Memory-recall tune on the current or a given frequency; band switch if no ATU |
| `^AN` | GET/SET | 1 or 2 | Select ATU antenna, `^AN1;` or `^AN2;` (ATU required) |
| `^SI` | GET/SET | T or A | ATU side relay: `^SIT;` transmitter side, `^SIA;` antenna side (ATU required) |
| `^BY` | GET/SET | N or B | ATU bypass: `^BYN;` not bypassed, `^BYB;` bypassed (ATU required) |
| `^SM` | SET | none or 5-digit kHz | Save the current tuner settings to memory for the frequency (ATU required) |
| `^RS` | SET | none | Reset the amplifier, equivalent to a power cycle |

**Monitoring (GET only):** `^PF` forward power, `^PV` reflected power, `^PI` input power, `^SW` SWR, `^SV` supply voltage, `^TM` temperature, `^TU` ATU installed, `^RV` firmware revision.

In a PX3 macro these travel PX3 → KX3 → KXPA100. The PX3 passes any command without a # prefix through to the KX3, and the KX3 forwards ^ commands to the amplifier. This routing is documented: the PX3 Programmer’s Reference uses #RVM; for PX3 firmware versus RVM; for KX3 firmware as its port-connectivity check. Formats come from the KXPA100 Amplifier Command Reference. Confirmed from the manuals and firmware, not on hardware.

## Where the documents and firmware differ

The firmware settles the automatic marker step sizes. The Programmer’s Reference is right about CW and data, and the 01.48 release notes are wrong.

| Span | USB, LSB, AM, FM step | CW and data step |
| --- | --- | --- |
| Below 5 kHz | 10 Hz | 2 Hz |
| 5 to below 10 kHz | 20 Hz | 10 Hz |
| 10 to below 50 kHz | 50 Hz | 20 Hz |
| 50 to below 100 kHz | 100 Hz | 50 Hz |
| 100 kHz and above | 200 Hz | 100 Hz |

The function at `0xFA04` chooses these steps for `#MAA` and `#MBA` when no step number is given.

- **Span range:** both documents print the second range as “2-9.99 kHz”. The code starts it at 5 kHz.
- **Macro file name:** the reference says `macros.txt`. In the firmware, both export and import use `px3macro.txt`.
- **Firmware load command:** the reference lists `#LD`. The firmware compares against `LDM`.

## The KX3 serial bridge

The PX3 sits inline between the PC and the KX3: the computer's CAT software connects to the
PX3, and the PX3 connects to the KX3. It is a **transparent bidirectional bridge** that also
*snoops* the traffic to drive its own display.

- **Two UARTs.** `U1` faces the **KX3**; `U2` faces the **host/PC** (the boot loader receives
  firmware downloads on U2, which fixes the orientation). Byte-level accessors wrap each port:
  U1 read `0x2458` / write `0x2492`, U2 read `0x2480` / write `0x246A`, with `strlen`
  (`0x24A8`) and `strncpy` (`0x24B4`) beside them.
- **Passthrough runs in the two RX interrupts.** The U1-RX handler (`0x189D0`) forwards each
  byte from the KX3 to the host (U1→U2); the U2-RX handler (`0x18F68`) forwards each host byte
  to the KX3 (U2→U1). PC↔KX3 CAT traffic therefore flows through untouched.
- **The PX3 snoops the KX3→host stream** into a buffer at `0x405C` and parses it in the
  combined spectrum/serial routine (`0x1728E`): it splits on `;` / `|`, strips the high bit,
  and pulls fixed fields out of the response (RIT/XIT flags, DATA sub-mode, the frequency).
  The field layout matches the KX3 **`IF`** status response — the single message carrying
  frequency, mode, RIT/XIT and DATA sub-mode together, which is what a panadapter needs from
  one poll. Parsed fields are compared against **cached state held in RAM structures** (near
  `0xCCC0` and `0xCF00`, via the `strncmp` helper `0x2570`) so the screen is redrawn only when
  a value actually changes.
- **The PX3 also sends to the KX3 actively**, through a dedicated blocking "send-string to the
  KX3 UART" routine (`0x23C0`: it polls `U1STA`, then writes `U1TXREG` until the string's
  null — the only `U1TXREG` writers are inside it and the passthrough accessor). It has seven
  callers, and the command strings are **built in RAM buffers** (e.g. `0xCC3F`, `0xCF9C`)
  rather than stored as flash constants — i.e. the PX3 formats CAT commands on the fly
  (frequency, etc.) instead of sending fixed literals. (`FI`, the KX3's "I.F. center
  frequency" command, is documented as "intended for use with panadapters.")

Having *both* firmwares is the advantage here: the PX3's parser can be read directly against
the KX3's own CAT response formats (see the companion
[KX3 project](https://github.com/ssamjung2/Elecraft-KX3)), so each side explains the other.
The exact set of CAT commands the PX3 emits is the remaining piece — they're assembled in RAM
at runtime, so enumerating them needs tracing the seven build sites or a serial capture.

## Open questions

- [ ] Export macros once on a PX3 to confirm the file is `px3macro.txt`
- [ ] Find what turns on tech mode and which items it reveals
- [ ] Confirm what `#MSD` returns and on which serial port
- [ ] Confirm that `#TT` does nothing

## Sources

- PX3 firmware image `px3m0148.hex`, version 01.48
- PX3 firmware release notes, MCU 1.48, 02/08/2017
- Elecraft PX3 Programmer’s Reference, Rev. A6
- Elecraft PX3 Owner’s Manual, E740229

* [Elecraft K3/K3S/KX3/KX2 command reference](https://radiolabme.github.io/elecraft-docs/reference/k3-commands/) (community HTML edition)

- Elecraft K3S/K3/KX3/KX2 Programmer’s Reference, Rev. G5
- Elecraft KXPA100 Amplifier Command Reference

---

*[0. Overview](00-overview.md) · [2. Spectrum processing →](02-spectrum-processing.md) · [README](../README.md)*
