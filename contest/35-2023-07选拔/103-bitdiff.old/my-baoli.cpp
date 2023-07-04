#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int N, M;
char a[MAX_N], b[1 << 16 | 5];

inline char get_b(int i) {
    return b[i >> 16] ^ b[i & 0xffff];
}

int main() {
    scanf("%d%d", &N, &M);
    scanf("%s", a + 1);
    for (int i = 1; i <= N; i ++) {
        a[i] -= '0';
    }
    for (int i = 0; i < 1 << 15; i ++) {
        b[i << 1] = b[i];
        b[i << 1 | 1] = b[i] ^ 1;
    }
    for (int i = 1; i <= M; i ++) {
        int op, l, r, L, R, ans = 0;
        scanf("%d", &op);
        if (op == 1) {
            scanf("%d", &l);
            a[l] ^= 1;
        } else {
            scanf("%d%d%d%d", &l, &r, &L, &R);
            for (; l <= r; l ++, L ++) {
                ans += a[l] ^ b[L & 0xffff] ^ b[L >> 16];
            }
            printf("%d\n", ans);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}