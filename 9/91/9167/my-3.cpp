#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;
typedef __uint128_t u128;

inline u128 read_128() {
    u128 x = 0;
    char c = getchar();
    for (; c < '0'; c = getchar());
    for (; c >= '0' && c <= '9'; c = getchar()) x = x * 10 + (c - '0');
    return x;
}
inline void write_128(u128 x) {
    if (x == 0) return (void)putchar('0');
    static char o[100];
    int i = 0;
    for (; x; x /= 10) o[i ++] = x % 10 + '0';
    for (; i --; ) putchar(o[i]);
}
inline void write_128b(int l, u128 x) {
    for (int i = l - 1; i >= 0; i --) {
        putchar((x >> i & 1) + '0');
    }
}

const int MAX_N = 150 + 5;
const int MAX_K2 = 1 << 5 | 5;
int T, N, M, K, nd, logn;
int pc[MAX_K2];
u128 ans, a[MAX_N], c[MAX_N], d[MAX_N];

void calcul(u128 mask) {
    static u128 b[MAX_N];
    static int cnt[MAX_N][MAX_K2][2];
    int n = 0;
    for (int i = 0; i < N; i ++) {
        u128 x = a[i] & mask ^ mask;
        int s = 0;
        for (int j = 0; j < n; j ++) {
            if (x > (x ^ b[j])) {
                s |= 1 << j;
                x ^= b[j];
            }
        }
        if (x) {
            s |= 1 << n;
            b[n ++] = x;
        }
        // printf("    i=%d,s=%d\n", i, s);
        for (int j = 0; j < M; j ++) {
            cnt[j][s][a[i] >> j & 1] ++;
        }
    }
    u128 sum = 0;
    for (int j = 0; j < M; j ++) {
        if (mask >> j & 1) {
            sum += (u128)N << j;
        } else {
            // printf("    j=%d, cnt=", j);
            // for (int s = 0; s < 1 << n; s ++) {
            //     printf("(%d,%d)", cnt[j][s][0], cnt[j][s][1]);
            // }
            // printf("\n");
            int tm = 0, tx = 0;
            for (int x = 0; x < 1 << n; x ++) {
                int t = 0;
                for (int s = 0; s < 1 << n; s ++) {
                    t += cnt[j][s][pc[s & x]];
                }
                // tm = max(tm, t);
                // printf("        j=%d, t=%d,x=%d\n", j, t, x);
                if (tm < t) tm = t, tx = x;
            }
            // printf("    j=%d, tm=%d,tx=%d\n", j, tm, tx);
            sum += (u128)tm << j;
        }
    }


    // printf("mask=");
    // write_128b(M, mask);
    // printf(", sum=");
    // write_128(sum);
    // printf("\n");


    ans = max(ans, sum);
    for (int j = 0; j < M; j ++) {
        for (int s = 0; s < 1 << n; s ++) {
            cnt[j][s][0] = cnt[j][s][1] = 0;
        }
    }
}
void dfs(int i, int im, int k, u128 mask) {
    if (k == K) return calcul(mask);
    if (i < im) return;
    u128 x = c[i];
    for (int j = 0; j < nd; j ++) {
        x = min(x, x ^ d[j]);
    }
    if (!x) {
        dfs(i - 1, im, k, mask);
    } else {
        if (k < K) {
            d[nd ++] = x;
            dfs(i - 1, im, k + 1, mask | (u128)1 << i);
            nd --;
        }
        if (k + i - im >= K) {
            dfs(i - 1, max(im, i - logn), k, mask);
        }
    }
}

int main() {
    for (int i = pc[0] = 1; i < 32; i ++) {
        pc[i] = pc[i >> 1] ^ (i & 1);
    }
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d%d", &N, &M, &K);
        logn = ceil(log2(N));
        for (int i = 0; i < N; i ++) {
            a[i] = read_128();
            for (int j = 0; j < M; j ++) {
                c[j] |= (a[i] >> j & 1) << i;
            }
        }
        ans = 0, nd = 0;
        dfs(M - 1, 0, 0, 0);
        write_128(ans), putchar('\n');

        for (int i = 0; i < N; i ++) a[i] = 0;
        for (int i = 0; i < M; i ++) c[i] = 0;
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}