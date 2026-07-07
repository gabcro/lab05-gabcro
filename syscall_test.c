#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/syscall.h>
#include <unistd.h>

#ifndef __NR_set_value
#define __NR_set_value 473
#endif

#ifndef __NR_get_value
#define __NR_get_value 474
#endif

static void die_syscall(const char *name)
{
	fprintf(stderr, "%s failed: %s\n", name, strerror(errno));
	exit(EXIT_FAILURE);
}

int main(int argc, char **argv)
{
	long value = 42;
	long read_back = 0;

	if (argc > 1) {
		char *end;

		errno = 0;
		value = strtol(argv[1], &end, 10);
		if (errno || *end != '\0') {
			fprintf(stderr, "invalid value: %s\n", argv[1]);
			return EXIT_FAILURE;
		}
	}

	if (syscall(__NR_set_value, value) < 0)
		die_syscall("set_value");

	if (syscall(__NR_get_value, &read_back) < 0)
		die_syscall("get_value");

	printf("kernel value: set=%ld get=%ld\n", value, read_back);

	if (read_back != value) {
		fprintf(stderr, "mismatch between written and read values\n");
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}
