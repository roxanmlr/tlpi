#include <fcntl.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	if (argc != 3)
		usageErr("%s oldfile newfile\n", argv[0]);
	int flags = O_CREAT | O_APPEND | O_WRONLY;
	int mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;
	int outfd = open(argv[2], flags, mode);
	if (outfd == -1)
		errExit("opening file %s\n", argv[2]);
	int infd = open(argv[1], O_RDONLY);
	if (infd == -1)
		errExit("opening file %s\n", argv[1]);
	off_t siz = lseek(infd, 0, SEEK_END);
	if (siz == -1)
		fatal("Seek failed\n");
	if (ftruncate(outfd, siz) == -1)
		fatal("Fail to truncate\n");
	ssize_t nreads = 0;
	char buf[BUFSIZ];
	while ((nreads = read(infd, buf, BUFSIZ)) != -1 && nreads) {
		ssize_t nholes = 0;
		for (; nholes < nreads && !buf[nholes]; nholes++) ;
		if (lseek(outfd, nholes, SEEK_CUR) == -1)
			fatal("Seek failed\n");
		if (write(outfd, buf + nholes, nreads - nholes) !=
		    (nreads - nholes))
			fatal("Incomplete write\n");
	}
	if (nreads == -1)
		errExit("Write Error\n");
	close(outfd);
}
