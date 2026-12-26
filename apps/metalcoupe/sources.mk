# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (c) 2026 David Crespo Tascón
# The SAM's sources, for the kernel (Makefile) and the PC (host/Makefile)
SAM_BASE  = third_party/simcoupe/Base
SAM_CORE  = $(addprefix $(SAM_BASE)/,BlipBuffer BlueAlpha CPU Clock Disk Drive Events Frame Joystick Keyin Memory Mouse \
	    Parallel Paula SAMIO SAMVox SID Sound Stream Util) \
	    $(addprefix third_party/saasound/src/,SAAAmp SAADevice SAAEnv SAAFreq SAAImpl SAANoise SAASndC SAASound)
SAM_RESID = $(addprefix third_party/resid/,envelope extfilt filter pot sid version voice wave wave6581_PST wave6581_PS_ \
	    wave6581_P_T wave6581__ST wave8580_PST wave8580_PS_ wave8580_P_T wave8580__ST)
SAM_FLAGS = -Imachine/shim -I$(SAM_BASE) -Ithird_party/z80 -Ithird_party/saasound/include -Ithird_party/saasound/src \
	    -Ithird_party/resid -Imachine -DHAVE_CONFIG_H -DVERSION=\"0.16\"
