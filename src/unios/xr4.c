/* xr4.c - calls of X11R4 that the X11R3 of OMRON UniOS-U does not have, as
 * far as Tk needs them (see ../mkunios) */
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xatom.h>
char *calloc(), *malloc();

XSizeHints *XAllocSizeHints()
{
	return (XSizeHints *)calloc(1, sizeof(XSizeHints));
}

XClassHint *XAllocClassHint()
{
	return (XClassHint *)calloc(1, sizeof(XClassHint));
}

/* only for one string */
Status XStringListToTextProperty(list, n, p) char **list; int n; XTextProperty *p;
{
	if (n != 1 || !(p->value = (unsigned char *)malloc(strlen(*list) + 1)))
		return 0;
	strcpy(p->value, *list);
	p->encoding = XA_STRING;
	p->format = 8;
	p->nitems = strlen(*list);
	return 1;
}

XSetWMName(d, w, p) Display *d; Window w; XTextProperty *p;
{
	XChangeProperty(d, w, XA_WM_NAME, p->encoding, p->format,
		PropModeReplace, p->value, (int)p->nitems);
}

/* the 18 longs of ICCCM: X11R3 takes the first 15 */
XSetWMNormalHints(d, w, h) Display *d; Window w; XSizeHints *h;
{
	long v[18];

	v[0] = h->flags;
	v[1] = h->x;
	v[2] = h->y;
	v[3] = h->width;
	v[4] = h->height;
	v[5] = h->min_width;
	v[6] = h->min_height;
	v[7] = h->max_width;
	v[8] = h->max_height;
	v[9] = h->width_inc;
	v[10] = h->height_inc;
	v[11] = h->min_aspect.x;
	v[12] = h->min_aspect.y;
	v[13] = h->max_aspect.x;
	v[14] = h->max_aspect.y;
	v[15] = h->base_width;
	v[16] = h->base_height;
	v[17] = h->win_gravity;
	XChangeProperty(d, w, XA_WM_NORMAL_HINTS, XA_WM_SIZE_HINTS, 32,
		PropModeReplace, (unsigned char *)v, 18);
}

Status XIconifyWindow(d, w, scr) Display *d; Window w; int scr;
{
	XEvent e;

	e.type = ClientMessage;
	e.xclient.window = w;
	e.xclient.message_type = XInternAtom(d, "WM_CHANGE_STATE", False);
	e.xclient.format = 32;
	e.xclient.data.l[0] = IconicState;
	return XSendEvent(d, RootWindow(d, scr), False,
		SubstructureRedirectMask | SubstructureNotifyMask, &e);
}

Status XWithdrawWindow(d, w, scr) Display *d; Window w; int scr;
{
	XEvent e;

	XUnmapWindow(d, w);
	e.type = UnmapNotify;
	e.xunmap.event = RootWindow(d, scr);
	e.xunmap.window = w;
	e.xunmap.from_configure = False;
	return XSendEvent(d, RootWindow(d, scr), False,
		SubstructureRedirectMask | SubstructureNotifyMask, &e);
}
