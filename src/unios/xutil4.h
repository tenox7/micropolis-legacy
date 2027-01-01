/* what X11R4 has more than the X11R3 of OMRON UniOS-U, as far as Tk needs
 * it (../mkunios puts this at the end of X11/Xutil.h). The calls are in
 * xr4.c. */
#ifndef _UNIOS_XUTIL4
#define _UNIOS_XUTIL4
#define PBaseSize (1L << 8)
#define PWinGravity (1L << 9)
#define WithdrawnState 0
typedef struct {
	unsigned char *value;
	Atom encoding;
	int format;
	unsigned long nitems;
} XTextProperty;
extern XSizeHints *XAllocSizeHints();
extern XClassHint *XAllocClassHint();
#endif
