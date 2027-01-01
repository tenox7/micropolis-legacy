# Micropolis Legacy

This is a fork of [Micropolis Activity](https://github.com/SimHacker/micropolis/tree/master/micropolis-activity). It's uses the ["old gen"](https://wiki.laptop.org/go/Micropolis#Old_Generation:_C_TCL/Tk_Micropolis) source code, which had only minor, cosmetic changes compared to the [DUX SimCity for Unix](https://web.archive.org/web/19970714233606/http://www.dux.com/simctyux.html). It expects assets from the original game, effectively reversing changes mentioned in [here](https://raw.githubusercontent.com/SimHacker/micropolis/master/micropolis-activity/src/PLAN.txt). Targets vintage Unix systems not supported by the commercial version.


![Micropolis-IRIX](simirix.png)

## Installation

Download a demo version of [DUX SimCity for Unix](https://web.archive.org/web/19970714233306/http://www.dux.com/demo.html) also mirrored [here](http://osarchive.org/apps/simcity) and [here](http://tenox.pdp-11.ru/apps/simcity/).

Unpack the tarball to a folder on your disk, typically under `/usr/SimCity`.

Replace `/usr/SimCity/res/sim` with the binary from the releases folder (or compile yourself). 

## Troubleshooting

### Couldn't add a player on :0.0...

Most commonly this is an authorization issue. Try running `xhost +`.

Second most common problem is lack of 8-bit color display or visual. Try changing number of colors to 8bpp or add add a 8bpp visual.

### The window editor is too small on a modern screen

Edit `res/weditor.tcl` and change "wm maxsize ..."

### Some text is in a typewriter font

The X server has only 100 dpi fonts. In `res/simcity.tcl`, find `Medium` in `FontInfo` and add a line with `{-Adobe-Helvetica-Bold-R-Normal-*-80-100-100-*}`.

## Currently supported OS

Binaries available for:

- Apple A/UX 3.1 (m68k)
- AViiON DG/UX 4.20 (x86)
- Dell UNIX SVR4 2.2 (x86)
- HP-UX 11i-v1 (hppa2)
- HP-UX 11i-v3 (ia64,hppa2)
- IBM AIX 4.3, 5.1 (ppc, ia64)
- MIPS RISC/os 4.52 (mips)
- Motorola SVR4 (m88k)
- NCR MP-RAS 3.02 (x86)
- OMRON UniOS-U 1.40 (m68k)
- SCO OpenServer 5.0.7 / Open Desktop (x86)
- Sequent DYNIX/ptx 4.1 (x86)
- SGI IRIX 6.5 (mips)
- Siemens Reliant UNIX 5.45 (mips)
- Siemens SINIX-Z 5.42 (x86)
- Sony NEWS-OS 3.2, 3.3, 4.1C (m68k)
- Sony NEWS-OS 4.1R, 4.2.1R, 5.0.1U, 5.0.2U, 6.1.2 (mips)
- Sun Solaris 2.5.1 (ppc)
- Sun Solaris 9 (x86)

## Upcoming

- UnixWare
- DG/UX 88k
- Minix
- Ultrix
- Interactive Unix
- Solaris (amd64)
- NextStep via CubX

## Legal

- License: GPL
- Copyright (C) 1989 - 2007 Electronic Arts Inc.
