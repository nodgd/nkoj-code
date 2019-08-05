#include <cstdio>

using namespace std;

const int MAX_N = 100000000 + 5;
const int MAX_P = 10000000 + 5;

int n;
int p[MAX_N];
int prime[MAX_P];
int prime_count;

int main() {
    n = 100000000;
    for (int i = 2; i <= n; i ++) {
        p[i] = 1;
    }
    prime_count = 0;
    for (int i = 2; i <= n; i ++) {
        if (p[i]) {
            prime[++ prime_count] = i;
        }
        p[i] += p[i - 1];
        for (int j = 1; j <= prime_count && i * prime[j] <= n; j ++) {
            p[i * prime[j]] = 0;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    int step = 100000;
    printf("int prime_step = %d;\n", step);
    printf("int prime_count[] = {");
    for (int i = 0; i <= 1000; i ++) {
        printf("%d,", p[i * step]);
    }
    printf("};\n");
    return 0;
}