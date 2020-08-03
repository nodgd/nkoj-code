#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 200000 + 5;

int N, M;
i64 K;
char s[MAX_N];
int sa[MAX_N], rk[MAX_N], hei[MAX_N];

void calcul_sa() {
    static int cnt[MAX_N], sb[MAX_N], rk_[MAX_N];
    int i, j, k = 26, m, *rko = rk, *rkn = rk_;
    for (i = 1; i <= N; i ++) cnt[s[i] - 'A' + 1] ++;
    for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
    for (i = N; i >= 1; i --) sa[cnt[s[i] - 'A' + 1] --] = i;
    for (i = 1; i <= k; i ++) cnt[i] = 0;
    for (i = 1, k = 0; i <= N; i ++) rk[sa[i]] = k += s[sa[i]] != s[sa[i - 1]];
    for (m = 1; m < N && k < N; m <<= 1) {
        for (j = 1; j <= m; j ++) sb[j] = N - m + j;
        for (i = 1; i <= N; i ++) if (sa[i] > m) sb[j ++] = sa[i] - m;
        for (i = 1; i <= N; i ++) cnt[rko[i]] ++;
        for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
        for (i = N; i >= 1; i --) sa[cnt[rko[sb[i]]] --] = sb[i];
        for (i = 1; i <= k; i ++) cnt[i] = 0;
        for (i = 1, k = 0; i <= N; i ++) rkn[sa[i]] = k +=
            rko[sa[i]] != rko[sa[i - 1]] || rko[sa[i] + m] != rko[sa[i - 1] + m];
        swap(rko, rkn);
    }
    if (rko != rk) for (i = 1; i <= N; i ++) rk[i] = rko[i];
}
void calcul_hei() {
    for (int i = 1, k = 0; i <= N; i ++) {
        int j = sa[rk[i] - 1];
        for (k -= k > 0; s[i + k] == s[j + k]; k ++);
        hei[rk[i]] = k;
    }
}

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    N = 200000;
    M = 200000;
    s[1] = 'A' + rand() % 26;
    for (int i = 2, m = 1; i <= N; i ++) {
        if (i <= N * 0.25) {
            s[i] = s[i - m];
            if (i == m << 1) {
                s[i] = 'A' + rand() % 26;
                m <<= 1;
            }
        } else if (i <= N * 0.50) {
            if (i - N * 0.25 <= 5) {
                s[i] = 'A' + rand() % 26;
            } else {
                s[i] = s[i - 5];
            }
        } else if (i <= N * 0.75) {
            s[i] = 'A' + rand() % 26;
        } else {
            s[i] = s[i - 1 - rand() % 10];
        }
        // if (i % 72259 == 0) {
        //     s[i] = 'A' + rand() % 26;
        // } else {
        //     s[i] = s[1];
        // }
    }
    calcul_sa();
    calcul_hei();
    i64 n = N * (N + 1ll) >> 1;
    for (int i = 1; i <= N; i ++) {
        n -= hei[i];
    }
    fprintf(stderr, "n=%lld\n", n);
    M = min((i64) M, n);
    i64 K = 0;
    for (int i = 1; i <= 4; i ++) {
        K = K << 15 | rand();
    }
    K = K % n + 1;
    printf("%s\n", s + 1);
    printf("%d %lld\n", M, K);
    return 0;
}