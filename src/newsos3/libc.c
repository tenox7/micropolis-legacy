/* libc.c - calls that the C library of Sony NEWS-OS 3 and 4 does not have,
 * and that are not in ../tcl/compat and ../tclx/ossupp (see ../mknewsos) */
#include <stdio.h>
#include <math.h>
extern int sys_nerr, errno;
extern char *sys_errlist[], *malloc(), *getwd();

char *strdup(s) char *s;
{
	char *p = malloc((unsigned)strlen(s) + 1);
	if (p) strcpy(p, s);
	return p;
}

#ifndef mips	/* 4.1R and 4.2.1R have these */
int daylight;	/* for strftime() */

char *strerror(n) int n;
{
	return n >= 0 && n < sys_nerr ? sys_errlist[n] : "unknown error";
}

char *getcwd(buf, size) char *buf; int size;
{
	char path[1024];		/* MAXPATHLEN */
	if (!getwd(path) || strlen(path) >= size) return 0;
	return strcpy(buf, path) ? buf : 0;
}

double fmod(x, y) double x, y;
{
	double q;
	if (y == 0.0) return x;
	modf(x / y, &q);
	return x - q * y;
}

/* gcc's assert() calls this */
__eprintf(fmt, expr, line, file) char *fmt, *expr, *file; int line;
{
	fprintf(stderr, fmt, expr, line, file);
	fflush(stderr);
	abort();
}
#endif
