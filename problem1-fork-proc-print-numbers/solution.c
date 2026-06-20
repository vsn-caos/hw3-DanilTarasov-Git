#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
	if (argc != 2) {
		fprintf(stderr, "Usage: %s <N>\n", argv[0]);
		return 1;
	}

	int n = atoi(argv[1]);
	if (n < 1) return 0;

	int v = 1;
	while (1) {
		if (v < n)
			printf("%d ", v);
		else
			printf("%d\n", v);
		fflush(stdout);

		if (v == n) break;

		pid_t pid = fork();
		if (pid > 0) {
			wait(NULL);
			break;
		}
		v++;
	}

	return 0;
}
