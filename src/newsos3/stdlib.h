/* stdlib.h for Sony NEWS-OS 3, which has none (see ../mknewsos) */
#ifndef _NEWSOS3_STDLIB
#define _NEWSOS3_STDLIB
#include <sys/types.h>
extern int free(), qsort(), abs();
extern char *malloc(), *calloc(), *realloc(), *getenv();
extern double atof(), strtod();
extern long atol(), strtol();
extern unsigned long strtoul();
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#endif
