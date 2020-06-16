#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int P = 1000000000;

int N, M, V, NC;
int a[MAX_N], b[MAX_N], bv[100];
int p[MAX_N][10], sp[MAX_N], pc[MAX_N][10];
int c[1 << 20 | 5];
int f[10];

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("data/data1.in", "w", stdout);
    N = 200000;
    M = 50000;
    NC = 1 << 20;
    c[1] = 0;
    for (int m = 1, k = 1; m < NC; m <<= 1) {
        for (int i = 1; i < m; i ++) {
            c[m + i] = c[i];
        }
        int ci = k <= 4 ? k : k <= 15 ? 5 : k - 16 + 5;
        ci = max(0, min(ci, 9));
        c[m + m] = ci;
        k ++;
    }
    int off_a = (rand() << 15 | rand()) % (NC - N);
    for (int i = 1; i <= N; i ++) {
        a[i] = c[i + off_a];
    }
    int off_b = (rand() << 15 | rand()) % (N - M);
    for (int i = 1; i <= M; i ++) {
        b[i] = a[i + off_b];
    }
    fprintf(stderr, "A\n");
    int bbb = 0, sbb = 0;
    // for (int i = 0; i + M <= N; i ++) {
    //     int cnt = 0;
    //     for (int j = 1; j <= 100; j ++) {
    //         cnt += a[i + j] == b[j];
    //     }
    //     if (cnt >= 100 * (1 - 1.0 / 16)) {
    //         cnt = 0;
    //         for (int j = 1; j <= M; j ++) {
    //             cnt += a[i + j] == b[j];
    //         }
    //     }
    //     if (cnt >= M * (1 - 1.0 / 256)) {
    //         bbb ++;
    //         for (int j = 1; j <= M; j ++) {
    //             if (a[i + j] != b[j]) {
    //                 pc[i + j][b[j]] ++;
    //                 sbb ++;
    //             }
    //         }
    //     }
    // }
    int ccc = 0, scc=0;
    // for (int i = 1; i <= N; i ++) {
    //     int c = 0, t;
    //     for (int x = 0; x < 10; x ++) {
    //         c += pc[i][x];
    //     }
    //     if (c <= 1) {
    //         t = P - 3 - rand() % 3;
    //         sp[i] = P - t;
    //         p[i][a[i]] = t;
    //     } else {
    //         ccc ++;
    //         scc += c;
    //         for (int x = 0; x < 10; x ++) {
    //             p[i][x] = P / 10;
    //         }
    //     }
    // }
    for (int i = 1; i <= N; i ++) {
        if (a[i] < 6) {
            p[i][a[i]] = P;
        } else {
            for (int x = 0; x < 10; x ++) {
                p[i][x] = P / 10;
            }
        }
    }
    fprintf(stderr, "B    bbb=%d sbb=%d ccc=%d scc=%d\n", bbb, sbb, ccc, scc);
    for (int i = 1; i <= N; i ++) {
        int c = 0, mc = 0, c_ = 0;
        for (int x = 0; x < 10; x ++) {
            c += pc[i][x];
            mc = max(mc, pc[i][x]);
            c_ ++;
        }
        if (c) {
            int t = sp[i] / c_;
            for (int x = 0; x < 10; x ++) {
                if (pc[i][x] == mc) {
                    p[i][x] += t;
                    sp[i] -= t;
                }
            }
        }
        if (sp[i]) {
            int x = rand() % 10;
            p[i][x] += sp[i];
            sp[i] = 0;
        }
    }
    fprintf(stderr, "C\n");
    for (int x = 0; x < 10; x ++) {
        int y = rand() % (x + 1);
        f[x] = f[y];
        f[y] = x;
    }
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        for (int x = 0; x < 10; x ++) {
            printf("%d%c", p[i][f[x]], x < 9 ? ' ' : '\n');
        }
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d", f[b[i]]);
    }
    printf("\n");
    return 0;
}