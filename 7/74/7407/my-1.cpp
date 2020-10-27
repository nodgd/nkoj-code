#include <cstdio>

int main() {
    // freopen("lift.in", "r", stdin);
    // freopen("lift.out", "w", stdout);
    int T, N, M, a, b, c;
    scanf("%d", &T);
    for (int t = 1; t <= T; t ++) {
        scanf("%d%d%d%d%d", &N, &M, &a, &b, &c);
        int f1 = (c * a + b) % (N - 2) + 2;
        if (M == 1 && f1 == 2) {
            printf("-1\n");
        } else {
            printf("%d\n", N - 1 + (M + 1 >> 1));
        }
    }
    return 0;
}