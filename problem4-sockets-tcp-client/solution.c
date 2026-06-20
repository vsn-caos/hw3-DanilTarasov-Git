#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main(int argc, char *argv[]) {
	if (argc != 3) {
		fprintf(stderr, "Usage: %s <ipv4_addr> <port>\n", argv[0]);
		return 1;
	}

	int port = atoi(argv[2]);

	int sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock < 0) { perror("socket"); return 1; }

	struct sockaddr_in addr;
	memset(&addr, 0, sizeof(addr));
	addr.sin_family = AF_INET;
	addr.sin_port = htons((uint16_t)port);
	if (inet_aton(argv[1], &addr.sin_addr) == 0) {
		fprintf(stderr, "bad address: %s\n", argv[1]);
		return 1;
	}

	if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) { perror("connect"); return 1; }

	int number;
	while (scanf("%d", &number) == 1) {
		int32_t out = (int32_t)number;
		if (send(sock, &out, sizeof(out), 0) != (ssize_t)sizeof(out))
			break;

		int32_t in;
		ssize_t got = recv(sock, &in, sizeof(in), 0);
		if (got != (ssize_t)sizeof(in))
			break;
		printf("%d\n", (int)in);
		fflush(stdout);
	}

	close(sock);
	return 0;
}
