#
# XPM makefile for Dell UNIX System V Release 4.0 Issue 2.2 (i386).
#
# Built with Dell's cc in ANSI mode (-Xa) against Dell's X11R5 headers in
# /usr/X5/include. -DSVR4 picks string.h plus the bcopy/bzero macros in
# XpmI.h.
#

CC = cc -Xa
AR = ar r
RM = rm -f
LN = ln -s

XINCLUDE = /usr/X5/include

CDEBUGFLAGS = -O
DEFINES = -DZPIPE -DSVR4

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
