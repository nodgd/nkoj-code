#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;

int N, Q;
char s[MAX_N];
int sa[MAX_N], rk[MAX_N], lg2[MAX_N], hei[20][MAX_N];
i64 sc[MAX_N];

void calcul_sa() {
    static int cnt[MAX_N], sb[MAX_N], rk_[MAX_N];
    int i, j, k = 26, m, *rko = rk, *rkn = rk_;
    for (i = 1; i <= N; i ++) cnt[s[i] - 'a' + 1] ++;
    for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
    for (i = N; i >= 1; i --) sa[cnt[s[i] - 'a' + 1] --] = i;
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
        hei[0][rk[i]] = k;
    }
    for (int i = 2; i <= N; i ++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    for (int j = 1; j <= lg2[N]; j ++) {
        for (int i = 1; i + (1 << j) - 1 <= N; i ++) {
            hei[j][i] = min(hei[j - 1][i], hei[j - 1][i + (1 << j - 1)]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        sc[i] = sc[i - 1] + N - sa[i] + 1 - hei[0][i];
    }
}
bool kth_substring(i64 x, int &l, int &r) {
    if (x < 1 || x > sc[N]) {
        return false;
    }
    int i = lower_bound(sc + 1, sc + 1 + N, x) - sc;
    l = sa[i];
    r = sa[i] + hei[0][i] - 1 + x - sc[i - 1];
    return true;
}
int get_lcp(int i, int j) {
    if (i == j) {
        return N - i + 1;
    } else {
        i = rk[i], j = rk[j];
        swap(i, i < j ? i : j);
        int k = lg2[j - i];
        return min(hei[k][i + 1], hei[k][j - (1 << k) + 1]);
    }
}
int get_lcs(int i, int j) {
    int l = 0, r = min(i, j);
    while (l < r) {
        int mid = l + r + 1 >> 1;
        int lcp = get_lcp(i - mid + 1, j - mid + 1);
        if (lcp >= mid) {
            l = mid;
        } else {
            r = mid - 1;
        }
    }
    return l;
}

int main() {
    scanf("%d%d", &N, &Q);
    scanf("%s", s + 1);
    calcul_sa();
    calcul_hei();
    while (Q --) {
        i64 x, y;
        int l, r, p, q;
        scanf("%lld%lld", &x, &y);
        if (kth_substring(x, l, r) && kth_substring(y, p, q)) {
            x = min(get_lcp(l, p), min(r - l + 1, q - p + 1));
            y = min(get_lcs(r, q), min(r - l + 1, q - p + 1));
            printf("%lld\n", x * x + y * y);
        } else {
            printf("-1\n");
        }
    }
    return 0;
}