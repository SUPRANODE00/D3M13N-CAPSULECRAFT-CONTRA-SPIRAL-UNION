TARGET = psp_3d_nub
OBJS = main.o psp_input.o
# Optional VFPU math (UNVERIFIED until pspdev/PPSSPP build): make CFLAGS="-O2 -G0 -Wall -DPSP_VFPU_MATH"
CFLAGS = -O2 -G0 -Wall
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)
LIBS = -lpspgum -lpspgu -lpspctrl -lpspdisplay -lpspge -lm
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = PSP 3D Nub Demo
PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
