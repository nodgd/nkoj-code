#include <bits/stdc++.h>

using namespace std;

typedef unsigned int u32;

const int MAX_N = 500000 + 5;
const int MAX_K = 500 + 25;
const int P = 1000000007;

char N_[MAX_N];
int N, K, ans;
int inv[MAX_K];

inline void poly_copy(int b[], int a[]) {
    for (register int i = 0; i < K; i ++) {
        b[i] = a[i];
    }
}
inline void poly_sub(int c[], const int a[], const int b[]) {
    for (register int i = 0; i < K; i ++) {
        c[i] = a[i] - b[i], c[i] += c[i] < 0 ? P : 0;
    }
}
namespace Conv {
    int c_[1 << 12 | 5], *ch = c_;

    int* newarr(int n) {
        for (register int i = 0; i < n; i ++) ch[i] = 0;
        return (ch += n) - n;
    }
    void multi(int c[], const int a[], const int b[], int n) {
        if (n <= 4) {
            for (register int i = 0; i < n; i ++) {
                for (register int j = 0; j < n; j ++) {
                    c[i + j] = (c[i + j] + 1ll * a[i] * b[j]) % P;
                }
            }
        } else {
            int m = n >> 1, *aa = newarr(m), *bb = newarr(m), *cc = newarr(n);
            for (register int i = 0; i < m; i ++) aa[i] = a[i] - a[i + m], aa[i] += aa[i] < 0 ? P : 0;
            for (register int i = 0; i < m; i ++) bb[i] = b[i + m] - b[i], bb[i] += bb[i] < 0 ? P : 0;
            multi(c, a, b, m), multi(c + n, a + m, b + m, m), multi(cc, aa, bb, m);
            for (register int i = 0; i < n; i ++) cc[i] = ((u32)cc[i] + (u32)c[i] + (u32)c[i + n]) % P;
            for (register int i = 0; i < n; i ++) c[i + m] += cc[i], c[i + m] -= c[i + m] >= P ? P : 0;
            ch -= n << 1;
        }
    }
    inline void poly_extend(int a[], int t) {
        static int b[MAX_K], n;
        for (register int i = b[0] = 1; i < K; i ++) {
            b[i] = 1ll * b[i - 1] * t % P * inv[i] % P;
        }
        for (n = 1; n < K; n <<= 1);
        int *c = newarr(n << 1);
        multi(c, a, b, n);
        ch -= n << 1;
        poly_copy(a, c);
    }
}
using Conv::poly_extend;

int main() {
    static int a[MAX_K], b[MAX_K], c[MAX_K], d[MAX_K];
    scanf("%s%d", N_ + 1, &K);
    N = strlen(N_ + 1);
    int pre_c = 0, pre_n = 0, all_n = 0;
    for (int n = N - 1; n >= 0; n --) {
        pre_c += N_[N - n] == '1' && n >= K;
        pre_n = pre_n << 1 | (N_[N - n] - '0' && n >= K);
        pre_n -= pre_n >= P ? P : 0;
        all_n = all_n << 1 | N_[N - n] - '0';
        all_n -= all_n >= P ? P : 0;
    }

    inv[1] = 1;
    for (int i = 2; i <= K; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    a[0] = 1;
    for (int n = 0, n2 = 1; n < N && n < K; n ++, n2 <<= 1, n2 -= n2 >= P ? P : 0) {
        if (N_[N - n] == '1') poly_extend(c, n2), poly_sub(c, a, c);
        poly_copy(b, a), poly_extend(b, n2), poly_sub(a, a, b);
    }
    poly_extend(c, pre_n);
    for (int i = 0, t = pre_c & 1 ? P - 1 : 1; i < K; t = 1ll * t * ++ i % P) {
        c[i] = 1ll * c[i] * t % P;
    }

    for (int i = 0, nt = all_n; i < K; i ++, nt = 1ll * nt * all_n % P) {
        b[0] = 1, b[i + 1] = 0;
        for (int j = i + 1; j >= 1; j --) {
            b[j] += b[j - 1], b[j] -= b[j] >= P ? P : 0;
        }
        d[i + 1] = !i ? 1 : 1ll * (P - P / (i + 1)) * d[P % (i + 1)] % P;
        a[i] = 0;
        for (int j = 0; j < i; j ++) {
            a[i] = (a[i] + 1ll * a[j] * b[j]) % P;
        }
        a[i] = 1ll * (nt - a[i] + P) * d[i + 1] % P;
    }

    for (int i = 0, ai, t; i < K; i ++) {
        scanf("%d", &ai);
        t = a[i] - c[i], t += t < 0 ? P : 0;
        t += t & 1 ? P : 0, t >>= 1;
        ans = (ans + 1ll * ai * t) % P;
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}