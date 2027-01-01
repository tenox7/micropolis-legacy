/* stdlib.h for OMRON UniOS-U, which has none (see ../mkunios) */
#ifndef _UNIOS_STDLIB
#define _UNIOS_STDLIB
#include <sys/types.h>
typedef unsigned int size_t;
extern char *malloc(), *calloc(), *realloc(), *getenv();
extern void free();
extern double atof(), strtod();
extern long atol(), strtol();
extern unsigned long strtoul();
#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1
#endif
