#define _GNU_SOURCE
#include <sys/stat.h>
#include <fcntl.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	if (argc != 3)
		usageErr("%s oldfile newfile", argv[0]);
	int infd = open(argv[1], O_RDONLY);
	if (infd == -1)
		errExit("opening file %s", argv[1]);

	struct stat sb;
	if (fstat(infd, &sb) == -1)
		errExit("fstat");
	off_t siz = sb.st_size;
	int flags = O_CREAT | O_TRUNC | O_WRONLY;
	int outfd = open(argv[2], flags, sb.st_mode & 0777);
	if (outfd == -1)
		errExit("opening file %s", argv[2]);
	if (ftruncate(outfd, siz) == -1)
		errExit("Fail to truncate");
	off_t cur = 0;
	char buf[BUFSIZ];
	while (cur < siz) {
		off_t data_off = lseek(infd, cur, SEEK_DATA);
		if (data_off == -1) {
			if (errno == ENXIO)
				break;
			errExit("SEEK_DATA failed");
		}
		off_t hole_off = lseek(infd, data_off, SEEK_HOLE);
		if (hole_off == -1)
			errExit("SEEK_HOLE failed");
		if (lseek(infd, data_off, SEEK_SET) == -1
		    || lseek(outfd, data_off, SEEK_SET) == -1)
			errExit("Lseek failed");
		off_t rem = hole_off - data_off;
		while (rem > 0) {
			size_t to_read =
			    rem <
			    (off_t) sizeof(buf) ? (size_t)rem : sizeof(buf);
			ssize_t nreads = read(infd, buf, to_read);
			if (nreads == -1)
				errExit("Read Error");
			if (!nreads)
				break;
			ssize_t nwritten = 0;
			while (nwritten < nreads) {
				ssize_t nw = write(outfd, buf + nwritten,
						   nreads - nwritten);
				if (nw == -1)
					errExit("Fatal/incomplete write");
				nwritten += nw;
			}
			rem -= nreads;
		}
		cur = hole_off;
	}
	if (close(infd) == -1)
		errExit("close input");
	if (close(outfd) == -1)
		errExit("close output");
	exit(EXIT_SUCCESS);
}
