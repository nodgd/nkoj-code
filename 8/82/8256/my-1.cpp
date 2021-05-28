#include <bits/stdc++.h>

using namespace std;

const int MAX_D = 30000 + 5;

int T, D;
int f[MAX_D];

int main() {
    scanf("%d%d", &T, &D);
    T = min(T, D);
    for (int i = 1; i <= D; i ++) f[i] = 1e9;
    for (int i = T; i >= 1; i --) {
        for (int d = D; d >= i; d --) {
            for (int s = 1; s * i <= d && s * s <= f[d]; s ++) {
                f[d] = min(f[d], f[d - s * i] + s * s);
            }
        }
    }
    printf("%d\n", f[D]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}