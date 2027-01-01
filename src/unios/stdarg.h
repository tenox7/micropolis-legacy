/* stdarg.h for OMRON UniOS-U, which has only varargs.h (see ../mkunios) */
#ifndef _UNIOS_STDARG
#define _UNIOS_STDARG
typedef char *va_list;
#define va_start(l, last) (l = (char *)(&last + 1))
#define va_arg(l, t) (((t *)(l += sizeof(t)))[-1])
#define va_end(l)
#endif
