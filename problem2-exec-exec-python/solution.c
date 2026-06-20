#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main(void) {
	char expr[4096];
	if (fgets(expr, sizeof(expr), stdin) == NULL) return 1;
	expr[strcspn(expr, "\n")] = '\0';

	char code[4200];
	snprintf(code, sizeof(code), "print(%s)", expr);

	execlp("python3", "python3", "-c", code, (char *)NULL);
	return 1;
}
