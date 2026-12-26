# Ghidra scripts

These scripts reproduce the disassembly and decompilation artifacts in the parent
folder from an Elecraft PX3 firmware HEX image (01.48). Run them from Ghidra's Script
Manager against a project set up for the dsPIC33E processor (`dsPIC33E:LE:24:default`).

- **`Px3Pre.java`** — sets up the memory map / program image before auto-analysis.
- **`Px3Post.java`** — post-analysis export (listing, decompilation, function table) for the application.
- **`Px3Aux.java`** — the same for the auxiliary boot-loader region (`0x7FC000`).

## License

**The code in this folder is licensed under the GNU General Public License v3.0 or
later ([GPL-3.0-or-later](LICENSE)).** This is separate from the rest of the
repository: the documentation, diagrams, and original analysis (one level up and in
`docs/`) are under CC BY 4.0. See the repository [README](../../README.md) for the
full picture.
