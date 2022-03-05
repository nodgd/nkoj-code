#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;
typedef bitset<MAX_N> Vec;

int N, Q, K;
char buf[MAX_N];
Vec a[32][MAX_N], b, c, cc;


int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        scanf("%s", buf);
        Vec &ai = a[0][i];
        for (int j = 0; j < N; j ++) {
            ai[j] = buf[j] - '0';
        }
    }
    for (int t = 1; t < 30; t ++) {
        auto f = a[t - 1], g = a[t];
        for (int i = 0; i < N; i ++) {
            for (int k = 0; k < N; k ++) {
                if (f[i][k]) {
                    g[i] ^= f[k];
                }
            }
        }
    }
    for (int t = 0; t < 30; t ++) {
        auto f = a[t];
        for (int i = 0; i < N; i ++) {
            for (int j = i + 1; j < N; j ++) {
                if (f[i][j] != f[j][i]) {
                    f[i][j] = f[i][j] ^ 1;
                    f[j][i] = f[j][i] ^ 1;
                }
            }
        }
    }
    scanf("%s", buf);
    for (int i = 0; i < N; i ++) {
        b[i] = buf[i] - '0';
    }
    for (scanf("%d", &Q); Q --; ) {
        scanf("%d", &K);
        c = b;
        for (int t = 0; t < 30; t ++) {
            if (~K >> t & 1) continue;
            auto at = a[t];
            cc = 0;
            for (int k = 0; k < N; k ++) {
                if (c[k]) {
                    cc ^= at[k];
                }
            }
            c = cc;
        }
        for (int i = 0; i < N; i ++) {
            buf[i] = '0' + c[i];
        }
        printf("%s\n", buf);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}
