#include <cstdio>

const int MAX_N = 5000 + 5;

int N;
char a[MAX_N];
int f[MAX_N];

int main() {
    scanf("%d", &N);
    scanf("%s", a + 1);
    for (int i = 1; i <= N; i ++) {
        int fj = 0;
        for (int j = 1; j <= N; j ++) {
            int tmp = f[j];
            if (f[j] < f[j - 1]) {
                f[j] = f[j - 1];
            }
            if (a[i] == a[N + 1 - j] && f[j] < fj + 1) {
                f[j] = fj + 1;
            }
            fj = tmp;
        }
    }
    printf("%d\n", N - f[N]);
    return 0;
}