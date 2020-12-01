#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;
typedef unsigned long long u64;

const int MAX_N = 200000 + 5;
const u32 P1 = 1472583701, B1 = 101;
const u32 P2 = 1483697263, B2 = 97;

int N, M, K, LG, ans;
char a[MAX_N], b[MAX_N];
u64 b1[25], b2[25], fa[MAX_N][20], fb[MAX_N][20];

int main() {
    scanf("%s%s%d", a + 1, b + 1, &K);
    N = strlen(a + 1);
    M = strlen(b + 1);
    if (N < M) {
        printf("0\n");
        return 0;
    }
    b1[0] = B1, b2[0] = B2;
    for (int &i = LG = 1; 1 << i < N; i ++) {
        b1[i] = b1[i - 1] * b1[i - 1] % P1;
        b2[i] = b2[i - 1] * b2[i - 1] % P2;
    }
    for (int i = N; i >= 1; i --) {
        u64 t0 = a[i] - 'a' + 1, t1 = a[i] - 'a' + 1;
        fa[i][0] = t0 | t1 << 32;
        for (int j = 0; i + (1 << j + 1) - 1 <= N; j ++) {
            u64 x = fa[i + (1 << j)][j];
            t0 = (t0 + (x & 0xffffffff) * b1[j]) % P1;
            t1 = (t1 + (x >> 32) * b2[j]) % P2;
            fa[i][j + 1] = t0 | t1 << 32;
        }
    }
    for (int i = M; i >= 1; i --) {
        u64 t0 = b[i] - 'a' + 1, t1 = b[i] - 'a' + 1;
        fb[i][0] = t0 | t1 << 32;
        for (int j = 0; i + (1 << j + 1) - 1 <= N; j ++) {
            u64 x = fb[i + (1 << j)][j];
            t0 = (t0 + (x & 0xffffffff) * b1[j]) % P1;
            t1 = (t1 + (x >> 32) * b2[j]) % P2;
            fb[i][j + 1] = t0 | t1 << 32;
        }
    }
    for (int i = 1; i + M - 1 <= N; i ++) {
        int c = 0;
        for (int p = i, q = 1; q <= M; p ++, q ++) {
            for (int j = LG; j >= 0; j --) {
                if (q + (1 << j) - 1 <= M && fa[p][j] == fb[q][j]) {
                    p += 1 << j, q += 1 << j;
                }
            }
            if (q > M || ++ c > K) break;
        }
        ans += c <= K;
    }
    printf("%d\n", ans);
    return 0;
}