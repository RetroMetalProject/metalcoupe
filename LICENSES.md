# Licences

MetalCoupe 0.5.0.1 beta, build 3c67d027. Everything here not listed below is MetalCoupe's own: **GPL-3.0-or-later**,
Copyright (c) 2026 David Crespo Tascón (`COPYING`).

| Path | Licence | Notes |
|---|---|---|
| `apps/metalcoupe/third_party/simcoupe/` | GPL-2.0-or-later (`License.txt`), except `Base/BlipBuffer.*` (Shay Green) LGPL-2.1-or-later | SimCoupe 1.2.17 (github.com/simonowen/simcoupe, `1f96603`), by Simon Owen, after Allan Skillman, with Dave Laundon: the files of its core only; our changes marked `RASPMETAL` (`NOTICE`). Not the official version |
| `apps/metalcoupe/third_party/saasound/` | BSD-3-Clause (`LICENCE`) | SAASound (Dave Hooper), the SAA1099 sound chip; our changes marked `RASPMETAL` (`NOTICE`) |
| `apps/metalcoupe/third_party/z80/` | MIT (`LICENSE`), Copyright (c) 2017 Ivan Kosarev | The Z80, github.com/kosarev/z80, unchanged |
| `apps/metalcoupe/third_party/resid/` | GPL-2.0-or-later (`COPYING`) | reSID (Dag Lem), the SID, unchanged |
| `apps/metalcoupe/roms/` | **Not under the GPL, their owners'** | From SimCoupe 1.2.17, unchanged: `samcoupe.rom`, the SAM Coupé's ROM 3.0 by Dr Andy Wright (SimCoupe's ReadMe: "Dr Andy Wright - Permission to distribute the SAM ROMs"); `samdos2.sbt`, SAMDOS 2 by Miles Gordon Technology |
| `apps/metalcoupe/machine/shim/`, `apps/metalcoupe/machine/sam.cpp` | GPL-2.0-or-later in the files that say so | Headers in place of SimCoupe's desktop half, after SimCoupe's own, and the frame's loop after its `CPU::Run` |
| `components/rmui/fonts/` | Public domain | Made by `tools/psf2c.py` from console-setup's Terminus Bold and VGA fonts ("All console fonts are public domain by nature"), and `fixed5x7.h` by `tools/pcf2c.py` from X11's font-misc-misc ("Public domain font.  Share and enjoy."), its zero our own |
| `components/rmnetui/web/*.woff2` | Public domain | The file server's page's web fonts, made from the Terminus fonts above |
| `components/rmnetui/qrcodegen.c`, `qrcodegen.h` | MIT | Project Nayuki's QR Code generator library (github.com/nayuki/QR-Code-generator, `v1.8.0`), unchanged; its notice in each file |
| `components/rmnet/rmnet.cpp`'s `brcmf_*_le` structures | ISC (Broadcom Corporation, 2012; the notice is in the file) | The Wi-Fi chip's scan results, as Circle's `driver_circle.cpp` declares them |
| `patches/circle/` | GPL-3.0-or-later | Our changes to Circle's files (`NOTICE`) |
| `third_party/circle/` | GPL-3.0-or-later | Circle (Rene Stange), github.com/rsta2/circle; its `addon/fatfs` (FatFs by ChaN) has its own BSD-style licence, and its `boot/armstub/armstub8.S` (built into `armstub8-rpi4.bin`; Raspberry Pi (Trading) Ltd and Stephen Warren, modified for Circle) BSD-3-Clause |
| `third_party/circle/addon/wlan/` | Circle's own files GPL-3.0-or-later; the Broadcom Wi-Fi driver ported from Plan 9 (`ether4330.c` and its glue) "GNU General Public License ... version 2" (`addon/wlan/Plan9License`, UC Berkeley's release of Plan 9) | Circle's Wi-Fi add-on, distributed as part of Circle |
| `third_party/circle-stdlib/` | GPL-3.0 | circle-stdlib (Stephan Mühlstrasser), github.com/smuehlst/circle-stdlib |
| `third_party/circle-newlib/` | Its files' own, mostly BSD-style (`COPYING.NEWLIB`) | newlib for Circle, github.com/smuehlst/circle-newlib |
| `third_party/hostap/` | BSD (its `COPYING`) | hostap's WPA supplicant for Circle (github.com/rsta2/hostap), for Wi-Fi |

The commits of the four third-party repositories are in `third_party.txt`; each is an unmodified fork in the
RetroMetalProject organisation.
