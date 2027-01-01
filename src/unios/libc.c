/* libc.c - calls that the C library of OMRON UniOS-U does not have, and
 * that are not in ../tcl/compat and ../tclx/ossupp (see ../mkunios) */
#include <stdio.h>
#include <ctype.h>
#include <dirent.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/times.h>
#include <sys/resource.h>
extern int sys_nerr;
extern char *sys_errlist[], *malloc();

char *strerror(n) int n;
{
	return n >= 0 && n < sys_nerr ? sys_errlist[n] : "unknown error";
}

char *memmove(to, from, n) char *to, *from; int n;
{
	char *p = to;

	if (to < from)
		while (n-- > 0)
			*p++ = *from++;
	else
		while (n-- > 0)
			to[n] = from[n];
	return to;
}

strncasecmp(a, b, n) unsigned char *a, *b; int n;
{
	int x, y;

	for (; n > 0; --n) {
		x = isupper(*a) ? tolower(*a) : *a;
		y = isupper(*b) ? tolower(*b) : *b;
		if (x != y || !x)
			return x - y;
		++a, ++b;
	}
	return 0;
}

strcasecmp(a, b) char *a, *b;
{
	return strncasecmp(a, b, 32767);
}

/* read() gives the entries: 2 bytes of inode, 62 of name */
DIR *opendir(name) char *name;
{
	DIR *d = (DIR *)malloc(sizeof *d);

	if (!d)
		return 0;
	if ((d->fd = open(*name ? name : ".", 0)) < 0) {
		free((char *)d);
		return 0;
	}
	d->n = d->at = 0;
	return d;
}

struct dirent *readdir(d) DIR *d;
{
	struct direct *p;

	for (;;) {
		if (d->at >= d->n) {
			d->at = 0;
			if ((d->n = read(d->fd, d->buf, sizeof d->buf)) <= 0)
				return 0;
		}
		p = (struct direct *)(d->buf + d->at);
		d->at += sizeof *p;
		if (!p->d_ino && !p->d_name[0])	/* NFS: d_ino may be 0 */
			continue;
		d->e.d_ino = p->d_ino;
		strncpy(d->e.d_name, p->d_name, DIRSIZ);
		d->e.d_name[DIRSIZ] = 0;
		return &d->e;
	}
}

closedir(d) DIR *d;
{
	close(d->fd);
	free((char *)d);
	return 0;
}

mkstemp(name) char *name;
{
	char *mktemp();

	return open(mktemp(name), O_RDWR | O_CREAT | O_EXCL, 0600);
}
