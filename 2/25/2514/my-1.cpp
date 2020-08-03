#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int n, N;
char s[MAX_N], ans[MAX_N];
int sa[MAX_N], rk[MAX_N];

void calcul_sa() {
    static int cnt[MAX_N], sb[MAX_N], rk_[MAX_N];
    int i, j, k = 27, m, *rko = rk, *rkn = rk_;
    for (i = 1; i <= N; i ++) cnt[s[i]] ++;
    for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
    for (i = N; i >= 1; i --) sa[cnt[s[i]] --] = i;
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
    // for (printf("sa="), i = 1; i <= N; i ++) printf("%d%c", sa[i], i < N ? ' ' : '\n');
    // for (printf("rk="), i = 1; i <= N; i ++) printf("%d%c", rk[i], i < N ? ' ' : '\n');
}

int main() {
    scanf("%d", &n);
    N = n * 2 + 1;
    for (int i = 1; i <= n; i ++) {
        scanf("%s", s + i);
        s[N + 1 - i] = s[i] = s[i] - 'A' + 2;
    }
    s[n + 1] = 1;
    calcul_sa();
    for (int i = 1, l = 1, r = n; i <= n; i ++) {
        if (rk[l] < rk[N - r + 1]) {
            ans[i] = s[l ++] + 'A' - 2;
        } else {
            ans[i] = s[r --] + 'A' - 2;
        }
    }
    printf("%s\n", ans + 1);
    return 0;
}