#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;

int N, ans;
char a[MAX_N], b[MAX_N];

namespace SAM {
    int go[MAX_N][26], last[26];
    void build() {
        for (int i = N; i >= 0; i --) {
            for (int j = 0; j < 26; j ++) {
                go[i][j] = last[j];
            }
            if (i) last[a[i] - 'a'] = i;
        }
    }
    void solve(int l, int r) {
        int p = 0;
        for (int i = l; i <= N; i ++) {
            int c = b[i] - 'a';
            if (!(p = go[p][c])) return;
            ans += i >= r;
        }
    }
}
namespace SB {
    int sa[MAX_N], rk[MAX_N], hei[MAX_N];
    void calcul_sa() {
        static int cnt[MAX_N], sb[MAX_N], rk_[MAX_N];
        int i, j, k = 26, m, *rko = rk, *rkn = rk_;
        for (i = 1; i <= N; i ++) cnt[b[i] - 'a' + 1] ++;
        for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
        for (i = N; i >= 1; i --) sa[cnt[b[i] - 'a' + 1] --] = i;
        for (i = 1; i <= k; i ++) cnt[i] = 0;
        for (i = 1, k = 0; i <= N; i ++) rk[sa[i]] = k += b[sa[i]] != b[sa[i - 1]];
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
            for (k -= k > 0; b[i + k] == b[j + k]; k ++);
            hei[rk[i]] = k;
        }
    }
    void solve() {
        for (int i = 1; i <= N; i ++) {
            SAM::solve(i, i + hei[rk[i]]);
        }
    }
}

int main() {
    scanf("%d", &N);
    scanf("%s%s", a + 1, b + 1);
    SAM::build();
    SB::calcul_sa();
    SB::calcul_hei();
    SB::solve();
    printf("%d\n", ans);
    return 0;
}