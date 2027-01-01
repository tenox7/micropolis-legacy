/* for OMRON UniOS-U, whose select() takes int masks, for 32 files at most
 * (../mkunios puts this into sys/time.h) */
typedef struct {
	int fds_bits[1];
} fd_set;
#define FD_SETSIZE 32
#define FD_ZERO(p) ((p)->fds_bits[0] = 0)
#define FD_SET(n, p) ((p)->fds_bits[0] |= 1 << (n))
#define FD_CLR(n, p) ((p)->fds_bits[0] &= ~(1 << (n)))
#define FD_ISSET(n, p) ((p)->fds_bits[0] >> (n) & 1)
