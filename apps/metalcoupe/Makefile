# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (c) 2026 David Crespo Tascón
#
# metalcoupe (METALCOUPE, the SAM Coupé): build with `tools/rpi build metalcoupe`. A standard-library kernel
# on components/emu_platform: SimCoupe 1.2.17's core (third_party/simcoupe) and our glue (machine/sam.cpp). host/ runs
# the same machine on the PC.

COMPONENTS = rmlink rmfiles rmsettings rmapps rmui rmlook rmbrowse rminput rminputui rmvideo rmsound rmnet rmnetui emu_platform filecmd rmboot

include ../../mk/circle-stdlib.mk
include sources.mk

SAMOBJS	 = machine/sam.o machine/sam_outer.o machine/samlog.o machine/sam_rom.o $(addsuffix .o,$(SAM_CORE) $(SAM_RESID))

OBJS	= main.o $(SAMOBJS) \
	  emu_kernel.o rmfan.o emu_screens.o rmui.o rmlink.o rmsettings.o rmclock.o rmnet.o udpconnection.o rmnetui.o rmnetui_pi.o rmfileserver.o qrcodegen.o rmfiles.o rmapps.o rminput.o rmpadmap.o rmvideo.o \
	  rmsound.o usbdevicefactory.o usbgamepadxboxone.o \
	  emu_outer.o rminputui.o rminputui_pi.o emu_card.o emu_files.o rmlook.o rmlookvideo.o rmbrowse.o rmimage.o rmimagedevice.o fm.o fmscreen.o fmkeys.o fmhost.o

C_STANDARD = -std=gnu17

# SimCoupe's core with our headers in place of its desktop half (machine/shim) first; -O3 as its Release build
$(SAMOBJS) $(SAMOBJS:.o=.d): CFLAGS += -O3 -w $(SAM_FLAGS)

EXTRAINCLUDE += -I$(RASPMETAL)/components/emu_platform/compat

# rmnet and NETWORK, as the other emulators
DEFINE	+= -DEMU_RMNET
EXTRALIBS = $(CIRCLEHOME)/addon/wlan/hostap/wpa_supplicant/libwpa_supplicant.a $(CIRCLEHOME)/addon/wlan/libwlan.a \
	    $(CIRCLEHOME)/lib/sound/libsound.a

EXTRACLEAN = machine/*.o machine/*.d $(SAMOBJS) $(SAMOBJS:.o=.d)

include $(CIRCLEHOME)/Rules.mk
include ../../mk/circle-stdlib-end.mk

machine/sam_rom.o: roms/samcoupe.rom roms/samdos2.sbt

# reSID's C++ files are .cc, which Circle's rules don't know
%.o: %.cc
	@echo "  CPP   $@"
	@$(CPP) $(CPPFLAGS) -c -o $@ $<

%.d: %.cc
	@$(CPP) $(CPPFLAGS) -M -MG -MT $*.o -MT $@ -MF $@ $<

-include $(DEPS)
