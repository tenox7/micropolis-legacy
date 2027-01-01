/* dirent.h for OMRON UniOS-U, whose C library has no opendir() (see
 * ../mkunios). The calls are in libc.c. */
#ifndef _UNIOS_DIRENT
#define _UNIOS_DIRENT
#include <sys/types.h>
#include <sys/dir.h>
struct dirent {
	long d_ino;
	char d_name[DIRSIZ + 1];
};
/* OMRON's Xlib has calls with these names */
#define opendir u_opendir
#define readdir u_readdir
#define closedir u_closedir
typedef struct {
	int fd, n, at;
	struct dirent e;
	char buf[1024];
} DIR;
extern DIR *opendir();
extern struct dirent *readdir();
#endif
