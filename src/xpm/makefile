#
# XPM makefile for MIPS RISC/os 4.52 (RS2030).
#
# Built with xgcc (GCC 2.95.3 in the RISC/os BSD environment) against the
# X11R5 headers in /usr/X11R5/include. -DSYSV picks string.h plus the
# bcopy/bzero macros in XpmI.h.
#

CC = xgcc
AR = ar r
RM = rm -f
LN = ln -s

XINCLUDE = /usr/X11R5/include

CDEBUGFLAGS = -O
DEFINES = -DZPIPE -DSYSV

CFLAGS = $(CDEBUGFLAGS) $(DEFINES) -I. -I$(XINCLUDE)

OBJS= data.o create.o misc.o rgb.o scan.o parse.o hashtab.o \
      WrFFrP.o RdFToP.o CrPFrDat.o CrDatFrP.o \
      WrFFrI.o RdFToI.o CrIFrDat.o CrDatFrI.o \
      CrIFrBuf.o CrPFrBuf.o CrBufFrI.o CrBufFrP.o \
      RdFToDat.o WrFFrDat.o \
      Attrib.o CrIFrP.o CrPFrI.o Image.o Info.o RdFToBuf.o WrFFrBuf.o

all: ../X11/xpm.h libXpm.a

libXpm.a: $(OBJS)
	$(RM) libXpm.a
	$(AR) libXpm.a $(OBJS)

# sim includes <X11/xpm.h>, so expose this xpm.h under an X11 directory.
../X11/xpm.h: xpm.h
	@if [ -d ../X11 ]; then set +x; else (set -x; mkdir ../X11); fi
	$(RM) ../X11/xpm.h
	$(LN) ../xpm/xpm.h ../X11/xpm.h

clean:
	$(RM) *.o libXpm.a ../X11/xpm.h

$(OBJS): XpmI.h xpm.h
