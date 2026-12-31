/* What Micropolis needs of <sys/ipc.h>, <sys/shm.h>, <X11/extensions/XShm.h>
 * and <X11/extensions/shape.h>, for Sony NEWS-OS 3, which has none of them (see ../mknewsos).
 * The calls are in ../sim/noshm.c. */
#ifndef _NEWSOS3_SHM
#define _NEWSOS3_SHM
#define IPC_PRIVATE 0
#define IPC_CREAT 01000
#define IPC_RMID 0
typedef struct {
	unsigned long shmseg;
	int shmid;
	char *shmaddr;
	Bool readOnly;
} XShmSegmentInfo;
extern XImage *XShmCreateImage();
extern Pixmap XShmCreatePixmap();
extern char *shmat();
#define ShapeBounding 0
#define ShapeSet 0
#endif
