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
int T, N, M, K;
u128 ans, a[MAX_N], b[MAX_N];
int n, as[MAX_N], pc[MAX_K2], cnt[MAX_K2][2];

void build_linear(u128 l) {
    u128 mask = ((u128)1 << l) - 1 << M - l;
    n = 0;
    for (int i = 1; i <= N; i ++) {
        u128 x = a[i] & mask ^ mask;
        int &s = as[i] = 0;
        for (int j = 0; j < n; j ++) {
            if (x > (x ^ b[j])) {
                x ^= b[j], s |= 1 << j;
            }
        }
        if (x) s ^= 1 << n, b[n ++] = x;
        if (n > K) break;
    }
}
int get_mask_size() {
    int l = K, r = M;
    while (l < r) {
        int mid = l + r + 1 >> 1;
        build_linear(mid);
        if (n > K) r = mid - 1;
        else l = mid;
    }
    return l;
}

int main() {
    for (int i = pc[0] = 1; i < 32; i ++) {
        pc[i] = pc[i >> 1] ^ (i & 1);
    }
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d%d", &N, &M, &K);
        for (int i = 1; i <= N; i ++) {
            a[i] = read_128();
        }
        int L = get_mask_size();
        build_linear(L);
        // printf("L=%d\n", L);

        ans = 0;
        for (int j = M - 1; j >= 0; j --) {
            if (j >= M - L) {
                ans += (u128)N << j;
            } else {
                for (int i = 1; i <= N; i ++) {
                    cnt[as[i]][a[i] >> j & 1] ++;
                }
                int tm = 0;
                for (int x = 0; x < 1 << n; x ++) {
                    int t = 0;
                    for (int s = 0; s < 1 << n; s ++) {
                        t += cnt[s][pc[s & x]];
                    }
                    tm = max(tm, t);
                }
                ans += (u128)tm << j;
                for (int s = 0; s < 1 << n; s ++) {
                    cnt[s][0] = cnt[s][1] = 0;
                }
            }
        }
        write_128(ans), putchar('\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}