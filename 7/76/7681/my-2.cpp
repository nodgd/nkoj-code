#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 400000 + 5;

int A, B, N, K, ans;
char a[MAX_N], b[MAX_N];
int s[MAX_N], sa[MAX_N], rk[MAX_N], *hei;
int lg2[MAX_N], f[20][MAX_N];

void calcul_sa() {
    static int wp[MAX_N], wc[MAX_N], wr[MAX_N];
    int i, j, k = 27, m, *rkn = wr, *rko = rk;
    for (i = 1; i <= N; i ++) wc[s[i]] ++;
    for (i = 1; i <= k; i ++) wc[i] += wc[i - 1];
    for (i = N; i >= 1; i --) sa[wc[s[i]] --] = i;
    for (i = 1; i <= k; i ++) wc[i] = 0;
    for (i = 1, k = 0; i <= N; i ++) rk[sa[i]] = k += s[sa[i]] != s[sa[i - 1]];
    for (m = 1; m < N || k < N; m <<= 1) {
        for (j = 1; j <= m; j ++) wp[j] = N - m + j;
        for (i = 1; i <= N; i ++) if (sa[i] > m) wp[j ++] = sa[i] - m;
        for (i = 1; i <= N; i ++) wc[rko[i]] ++;
        for (i = 1; i <= k; i ++) wc[i] += wc[i - 1];
        for (i = N; i >= 1; i --) sa[wc[rko[wp[i]]] --] = wp[i];
        for (i = 1; i <= k; i ++) wc[i] = 0;
        for (i = 1, k = 0; i <= N; i ++) rkn[sa[i]] = k += rko[sa[i]] != rko[sa[i - 1]] || rko[sa[i] + m] != rko[sa[i - 1] + m];
        swap(rko, rkn);
    }
    if (rko != rk) for (i = 1; i <= N; i ++) rk[i] = wr[i];
}
void calcul_hei() {
    hei = f[0];
    for (int i = 1, k = 0; i <= N; i ++) {
        int j = sa[rk[i] - 1];
        for (k -= k > 0; s[i + k] == s[j + k]; k ++);
        hei[rk[i]] = k;
    }
    for (int i = 2; i <= N; i ++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    for (int j = 1; j <= lg2[N]; j ++) {
        for (int i = 1; i + (1 << j) - 1 <= N; i ++) {
            f[j][i] = min(f[j - 1][i], f[j - 1][i + (1 << j - 1)]);
        }
    }
}
inline int get_lcp(int x, int y) {
    x = rk[x];
    y = rk[y + A + 1];
    if (x > y) swap(x, y);
    x ++;
    int j = lg2[y - x + 1];
    return min(f[j][x], f[j][y - (1 << j) + 1]);
}
int check_one_position(int i) {
    for (int j = 1, k = 0; j <= B;) {
        int l = get_lcp(i, j);
        i += l, j += l;
        if (j <= B && ++ k > K) {
            return 0;
        }
        i ++, j ++;
    }
    return 1;
}

int main() {
    scanf("%s%s%d", a + 1, b + 1, &K);
    A = strlen(a + 1);
    B = strlen(b + 1);
    N = A + B + 1;
    for (int i = 1; i <= A; i ++) s[i] = a[i] - 'a' + 1;
    for (int i = 1; i <= B; i ++) s[i + A + 1] = b[i] - 'a' + 1;
    s[A + 1] = 27;
    calcul_sa();
    calcul_hei();
    for (int i = 1; i <= A - B + 1; i ++) {
        ans += check_one_position(i);
    }
    printf("%d\n", ans);
    return 0;
}