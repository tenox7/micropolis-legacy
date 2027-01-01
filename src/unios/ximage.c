/* ximage.c - color pictures for OMRON UniOS-U (see ../mkunios)
 *
 * Its X server (X11R3) wants as many bytes as if each line were filled up
 * to 32 bytes, but draws lines that are filled up to 4. Its Xlib sends 32:
 * so a picture with a width other than 32, 64, 96 ... comes out slanted.
 * And it says 64 bits a pixel where there are 8. mkunios makes cc call
 * these here. */
#include <X11/Xlib.h>
#include <X11/Xproto.h>
#define PAD(w) ((w) + 3 & ~3)
#define WIRE(w) ((w) + 31 & ~31)
#define HEAD sizeof(xPutImageReq)
char *malloc();

static unsigned long get8(im, x, y) XImage *im; int x, y;
{
	return im->data[y * im->bytes_per_line + x] & 255;
}

static int put8(im, x, y, v) XImage *im; int x, y; unsigned long v;
{
	im->data[y * im->bytes_per_line + x] = v;
	return 1;
}

static int add8(im, v) XImage *im; long v;
{
	int i, n = im->bytes_per_line * im->height;

	for (i = 0; i < n; ++i)
		im->data[i] += v;
	return 1;
}

static XImage *fix(im, bpl) XImage *im; int bpl;
{
	if (im && im->format == ZPixmap && im->depth == 8) {
		im->bits_per_pixel = 8;
		im->bytes_per_line = bpl ? bpl : PAD(im->width);
		im->f.get_pixel = get8;
		im->f.put_pixel = put8;
		im->f.add_pixel = add8;
	}
	return im;
}

XImage *uXCreateImage(d, v, depth, format, off, data, w, h, pad, bpl)
Display *d; Visual *v; unsigned depth, w, h; int format, off, pad, bpl;
char *data;
{
	return fix(XCreateImage(d, v, depth, format, off, data, w, h, pad,
		format == ZPixmap && depth == 8 ? 0 : bpl), bpl);
}

XImage *uXGetImage(d, dr, x, y, w, h, planes, format)
Display *d; Drawable dr; int x, y, format; unsigned w, h; unsigned long planes;
{
	XImage *im = fix(XGetImage(d, dr, x, y, w, h, planes, format), 0);
	int n, i, j;
	char *p, *q;

	if (!im || im->format != ZPixmap || im->depth != 8)
		return im;
	/* the server sends blocks of 8192 bytes, each with the lines at its
	 * start and the rest of their 32 bytes at its end */
	n = 8192 / WIRE(w);
	if (n < 1)
		n = 1;
	for (j = 0, q = im->data; j < h; ++j) {
		p = im->data + j / n * n * WIRE(w) + j % n * PAD(w);
		for (i = PAD(w); i > 0; --i)
			*q++ = *p++;
	}
	return im;
}

uXPutImage(d, dr, gc, im, sx, sy, dx, dy, w, h)
Display *d; Drawable dr; GC gc; XImage *im; int sx, sy, dx, dy, w, h;
{
	xPutImageReq *req;
	char *buf, *p, *q;
	int i, n, max, bpl;

	if (im->format != ZPixmap || im->depth != 8) {
		XPutImage(d, dr, gc, im, sx, sy, dx, dy, w, h);
		return;
	}
	if (sx < 0)
		w += sx, dx -= sx, sx = 0;
	if (sy < 0)
		h += sy, dy -= sy, sy = 0;
	if (w > im->width - sx)
		w = im->width - sx;
	if (h > im->height - sy)
		h = im->height - sy;
	if (w <= 0 || h <= 0)
		return;
	bpl = PAD(w);
	max = 32768 / WIRE(w);	/* lines in one request */
	if (max < 1)
		max = 1;
	if (!(buf = malloc((h < max ? h : max) * WIRE(w))))
		return;
	for (; h > 0; h -= n, sy += n, dy += n) {
		n = h < max ? h : max;
		q = buf;
		for (i = 0; i < n; ++i, q += bpl) {
			p = im->data + (sy + i) * im->bytes_per_line + sx;
			memcpy(q, p, w);
		}
		if (gc->dirty)
			_XFlushGCCache(d, gc);
		if (d->bufptr + HEAD > d->bufmax)
			_XFlush(d);
		req = (xPutImageReq *)(d->last_req = d->bufptr);
		d->bufptr += HEAD;
		d->request++;
		req->reqType = X_PutImage;
		req->format = ZPixmap;
		req->length = HEAD + WIRE(w) * n >> 2;
		req->drawable = dr;
		req->gc = gc->gid;
		req->width = w;
		req->height = n;
		req->dstX = dx;
		req->dstY = dy;
		req->leftPad = 0;
		req->depth = 8;
		_XSend(d, buf, WIRE(w) * n);
		if (d->synchandler)
			(*d->synchandler)(d);
	}
	free(buf);
}
