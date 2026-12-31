/*
 * MIPS RISC/os: the X servers (RISCwindows, X11R5) have no MIT-SHM, its
 * libXext has no XShm calls and the BSD libc has no SysV shared memory.
 * Micropolis asks the server for MIT-SHM at start and, without it, never
 * calls these. They only satisfy the linker.
 */
#include <X11/Xlib.h>

Bool XShmQueryVersion(d, major, minor, pixmaps)
     Display *d; int *major, *minor; Bool *pixmaps;
{ return False; }

int XShmPixmapFormat(d) Display *d; { return 0; }

Status XShmAttach(d, info) Display *d; char *info; { return 0; }

Status XShmDetach(d, info) Display *d; char *info; { return 0; }

XImage *XShmCreateImage(d, v, depth, format, data, info, w, h)
     Display *d; Visual *v; unsigned int depth; int format; char *data;
     char *info; unsigned int w, h;
{ return (XImage *)0; }

Pixmap XShmCreatePixmap(d, dr, data, info, w, h, depth)
     Display *d; Drawable dr; char *data; char *info;
     unsigned int w, h, depth;
{ return (Pixmap)0; }

Status XShmPutImage(d, dr, gc, im, sx, sy, dx, dy, w, h, send)
     Display *d; Drawable dr; GC gc; XImage *im; int sx, sy, dx, dy;
     unsigned int w, h; Bool send;
{ return 0; }

int shmget(key, size, flag) long key; int size, flag; { return -1; }

char *shmat(id, addr, flag) int id; char *addr; int flag; { return (char *)-1; }

int shmdt(addr) char *addr; { return -1; }

int shmctl(id, cmd, buf) int id, cmd; char *buf; { return -1; }

#ifdef NEWSOS3	/* Sony NEWS-OS 3 has no Shape extension either */
Bool XShapeQueryExtension(d, event, error)
     Display *d; int *event, *error;
{ return False; }

void XShapeCombineMask(d, w, kind, x, y, mask, op)
     Display *d; Window w; int kind, x, y; Pixmap mask; int op;
{ }
#endif
