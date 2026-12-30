TARGET = Carik
OBJS = src/main.o src/app.o src/aset.o
CFLAGS = -O2 -G0 -Wall -Wno-misleading-indentation -Wno-format-truncation -Wno-stringop-truncation -Isrc
LIBS = -lpspgu -lpspge -lpspdisplay -lpspctrl -lpsppower -lpsprtc
BUILD_PRX = 1
PSP_LARGE_MEMORY = 0
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = Carik - Catatan, Tugas, Agenda
PSP_EBOOT_ICON = media/ICON0.PNG
PSP_EBOOT_PIC1 = media/PIC1.PNG
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
