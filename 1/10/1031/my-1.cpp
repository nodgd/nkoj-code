#include <cstdio>

const int MOD_P = 7654321;

int N;

int main() {
    scanf("%d", &N);
    int fi = 1;
    int fj = 1;
    for (int i = 2; i <= N; i ++) {
        int t = fi + fj;
        t -= t >= MOD_P ? MOD_P : 0;
        fi = fj;
        fj = t;
    }
    printf("%d\n", fi);
    return 0;
}