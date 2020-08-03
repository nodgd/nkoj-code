#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;

int N;
int a[MAX_N], s[MAX_N];
int sa[MAX_N], rk[MAX_N], hei[MAX_N];

void calcul_sa() {
    static int cnt[MAX_N], sb[MAX_N], rk_[MAX_N];
    int i, j, k = 26, m, *rko = rk, *rkn = rk_;
    for (i = 1; i <= N; i ++) sa[i] = i;
    sort(sa + 1, sa + 1 + N, [&] (int i, int j) { return s[i] < s[j]; });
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
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        s[i - 1] = a[i] - a[i - 1] + 123456;
    }
    s[0] = 0;
    N --;
    calcul_sa();
    calcul_hei();
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = i + 1, h = N - sa[i] + 1; j <= N && h >= 4; j ++) {
            h = min(h, hei[j]);
            ans = max(ans, min(h, abs(sa[i] - sa[j]) - 1));
        }
    }
    printf("%d\n", ans < 4 ? 0 : ans + 1);
    return 0;
}