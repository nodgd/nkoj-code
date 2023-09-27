#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, M, L;
char s[MAX_N];
int sa[MAX_N], rk[MAX_N];

void calcul_SA() {
    static int cnt[MAX_N], p[MAX_N], rk_[MAX_N];
    int n = N << 1, i, j, k = 9, m, *rk0 = rk, *rk1 = rk_;
    for (i = 1; i <= n; i ++) cnt[s[i] - '0'] ++;
    for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
    for (i = n; i >= 1; i --) sa[cnt[s[i] - '0'] --] = i;
    for (i = 0; i <= k; i ++) cnt[i] = 0;
    for (i = 1, k = 0; i <= n; i ++) rk0[sa[i]] = k += s[sa[i]] != s[sa[i - 1]];
    for (m = 1; m < n && k < n; m <<= 1, swap(rk0, rk1)) {
        for (j = 1; j <= m; j ++) p[j] = n - m + j;
        for (i = 1; i <= n; i ++) if (sa[i] > m) p[j ++] = sa[i] - m;
        for (i = 1; i <= n; i ++) cnt[rk0[i]] ++;
        for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
        for (i = n; i >= 1; i --) sa[cnt[rk0[p[i]]] --] = p[i];
        for (i = 0; i <= k; i ++) cnt[i] = 0;
        for (i = 1, k = 0; i <= n; i ++) rk1[sa[i]] = k += rk0[sa[i]] != rk0[sa[i - 1]] || rk0[sa[i] + m] != rk0[sa[i - 1] + m];
    }
    if (rk0 != rk) for (i = 1; i <= n; i ++) rk[i] = rk0[i];
}

bool check(int k) {
    for (int s = 1, t; s <= L; s ++) {
        for (int i = 1, t = s; i <= M; i ++) {
            t += L - (rk[t] > k);
            if (t >= s + N) return 1;
        }
    }
    return 0;
}

int main() {
    scanf("%s%d", s + 1, &M);
    N = strlen(s + 1), L = (N - 1 + M) / M;
    for (int i = 1; i <= N; i ++) s[i + N] = s[i];
    calcul_SA();
    fprintf(stderr, "clock=%d\n", clock());
    int l = 1, r = N << 1;
    for (int mid; l < r; ) {
        check(mid = l + r >> 1) ? (r = mid) : (l = mid + 1);
    }
    int p = sa[l] - (sa[l] > N ? N : 0);
    s[p + L] = 0;
    printf("%s\n", s + p);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}