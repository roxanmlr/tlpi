#include <fcntl.h>
#include "tlpi_hdr.h"

int main(int argc, char *argv[])
{
	if (argc != 2)
		usageErr("%s file\n", argv[0]);
	int flags = O_CREAT | O_APPEND | O_WRONLY;
	int mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;
	int outfd = open(argv[1], flags, mode);
	if (outfd == -1)
		errExit("openning %s\n", argv[1]);
	ssize_t nreads = 0;
	char buf[BUFSIZ];
	while ((nreads = read(STDIN_FILENO, buf, BUFSIZ)) != -1 && nreads) {
		if (write(outfd, buf, nreads) != nreads)
			fatal("Incomplete write\n");
		if (write(STDOUT_FILENO, buf, nreads) != nreads)
			fatal("Incomplete write\n");
	}

	if (nreads == -1)
		errExit("Write Error\n");
	close(outfd);
}
