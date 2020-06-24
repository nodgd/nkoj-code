#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
long long ans;
char s[MAX_N];
int sa[MAX_N], rk[MAX_N], hei[MAX_N];

void calcul_sa() {
    static int wc[MAX_N], ws[MAX_N], wr[MAX_N];
    int Z = 26, *r0 = rk, *r1 = wr;
    for (int i = 1; i <= N; i ++) wc[s[i] - 'a' + 1] ++;
    for (int i = 1; i <= Z; i ++) wc[i] += wc[i - 1];
    for (int i = N; i >= 1; i --) sa[wc[s[i] - 'a' + 1] --] = i;
    for (int i = 1; i <= Z; i ++) wc[i] = 0;
    for (int i = !(Z = 0); i <= N; i ++) rk[sa[i]] = Z += s[sa[i]] != s[sa[i - 1]];
    for (int m = 1; m < N && Z < N; m <<= 1) {
        for (int i = 1; i <= m; i ++) ws[i] = N - m + i;
        for (int i = 1, j = m; i <= N; i ++) if (sa[i] > m) ws[++ j] = sa[i] - m;
        for (int i = 1; i <= N; i ++) wc[r0[i]] ++;
        for (int i = 1; i <= Z; i ++) wc[i] += wc[i - 1];
        for (int i = N; i >= 1; i --) sa[wc[r0[ws[i]]] --] = ws[i];
        for (int i = 1; i <= Z; i ++) wc[i] = 0;
        for (int i = !(Z = 0); i <= N; i ++) r1[sa[i]] = Z += r0[sa[i]] != r0[sa[i - 1]] || r0[sa[i] + m] != r0[sa[i - 1] + m];
        swap(r0, r1);
    }
    if (r0 == rk) return;
    for (int i = 1; i <= N; i ++) rk[i] = r0[i];
}
void calcul_hei() {
    for (int i = 1, k = 0; i <= N; i ++) {
        int j = sa[rk[i] - 1];
        for (k -= k > 0; s[i + k] == s[j + k]; k ++);
        hei[rk[i]] = k;
    }
}

int main() {
    scanf("%d%s", &N, s + 1);
    calcul_sa();
    calcul_hei();
    for (int i = 1; i <= N; i ++) {
        ans += N - sa[i] + 1 - hei[i];
    }
    printf("%lld\n", ans);
    return 0;
}