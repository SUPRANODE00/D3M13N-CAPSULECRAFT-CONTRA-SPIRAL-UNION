TARGET = psp_3d_vfpu_full
OBJS = main.o psp_input.o psp_audio.o
# Optional VFPU math (UNVERIFIED until pspdev/PPSSPP build): make CFLAGS="-O2 -G0 -Wall -DPSP_VFPU_MATH"
CFLAGS = -O2 -G0 -Wall
CXXFLAGS = $(CFLAGS) -fno-exceptions -fno-rtti
ASFLAGS = $(CFLAGS)
LIBS = -lpspgum -lpspgu -lpspvfpu -lpsprtc -lpspaudiolib -lpspaudio -lpspctrl -lpspdebug -lpspdisplay -lpspge -lm
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = PSP 3D VFPU Full
PSPSDK=$(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
