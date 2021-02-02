#include <bits/stdc++.h>

using namespace std;

typedef bitset<1024> Row;

const int MAX_N = 1000 + 5;

int N, n;
Row f[MAX_N], g[MAX_N], ans[MAX_N], a, b, c;

int main() {
    static char buf[MAX_N];
    scanf("%d", &N);
    b.reset(), c.reset();
    for (int i = 0; i < N; i ++) {
        scanf("%s", buf);
        a.reset();
        for (int j = 0; j < N; j ++) {
            a[j] = buf[j] == '#';
            // printf("%d", (int)a[j]);
        }
        // printf("\n");
        a ^= b << 1 ^ b ^ b >> 1 ^ c;
        a.reset(N);
        c = b, b = a;
        ans[i + 1] = a;
    }

    // printf("ans=\n");
    // for (int i = 0; i <= N; i ++) {
    //     for (int j = 0; j < N; j ++) {
    //         printf("%d", (int)ans[i][j]);
    //     }
    //     printf("\n");
    // }
    // printf("\n");


    for (int j = 0; j < N; j ++) {
        a.reset();
        b.reset(), b.set(j);
        c.reset();
        for (int i = 0; i < N; i ++) {
            a = b << 1 ^ b ^ b >> 1 ^ c;
            a.reset(N);
            c = b, b = a;
        }

        // printf("j=%d, a=", j);
        // for (int i = 0; i < N; i ++) printf("%d", (int)a[i]);

        b.reset(), b.set(j);
        for (int i = 0; i < N; i ++) {
            if (a[i] && f[i][i]) {
                a ^= f[i], b ^= g[i];
            }
        }
        // printf(", a=");
        // for (int k = 0; k < N; k ++) printf("%d", (int) a[k]);
        // printf(", b=");
        // for (int k = 0; k < N; k ++) printf("%d", (int) b[k]);
        for (int i = 0; i < N; i ++) {
            if (a[i]) {
                f[i] = a, g[i] = b;
                // printf(", i=%d", i);
                break;
            }
        }
        // printf("\n");
    }
    a = ans[N];
    for (int i = 0; i < N; i ++) {
        if (a[i]) {
            if (f[i][i]) {
                a ^= f[i], ans[0] ^= g[i];
            } else {
                printf("No solution\n");
                return 0;
            }
        }
    }
    a.reset(), b = ans[0], c.reset();
    for (int i = 0; i < N; i ++) {
        a = b << 1 ^ b ^ b >> 1 ^ c;
        a.reset(N);
        c = b, b = a;
        ans[i + 1] ^= a;
        for (int j = 0; j < N; j ++) {
            buf[j] = ans[i][j] ? '#' : '.';
        }
        buf[N] = 0;
        printf("%s\n", buf);
    }
    return 0;
}