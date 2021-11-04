// by sthing
#include <iostream>
#include <cstdio>
#include <cstring>
const int nn = 1e5 + 5;
FILE *in, *out;
int n, a, b, p[nn];
char str[nn];
int main() {
	in = fopen("input.txt", "r");
	out = fopen("output.txt", "r");
	fscanf(in, "%d %d %d", &n, &a, &b);
	fscanf(out, "%s", str + 1);
	if (strcmp(str + 1, "Yes"))
		return !printf("0");
	for (int i = 1; i <= n; i++)
        if (fscanf(out, "%d", p + i) != 1) 
            return !printf("0");
	if (p[1] != 1 || p[n] != 1) return !printf("0");
	for (int i = 2; i <= n; i++) {
		if (p[i] == 1ll * p[i - 1] * a % n) continue;
		if (p[i - 1] == 1ll * p[i] * a % n) continue;
		if (p[i] == 1ll * p[i - 1] * b % n) continue;
		if (p[i - 1] == 1ll * p[i] * b % n) continue;
		return !printf("0");
	}
	puts("1");
    return 0;
}
