#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
const int MAX_K = 500 + 5;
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
inline void poly_extend(int a[], int n) {
    static int nt[MAX_K];
    for (register int i = nt[0] = 1; i < K; i ++) {
        nt[i] = 1ll * nt[i - 1] * n % P * inv[i] % P;
    }
    for (register int i = K - 1; i >= 0; i --) {
        for (register int j = i - 1; j >= 0; j --) {
            a[i] = (a[i] + 1ll * a[j] * nt[i - j]) % P;
        }
    }
}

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
    return 0;
}