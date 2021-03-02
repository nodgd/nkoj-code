#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_E = 8000000 + 5;

int N, M, N0;
int ans[MAX_N];

int hei_[21][MAX_N], lg2[MAX_N];
struct SuffixArray {
    char s[MAX_N];
    int sa[MAX_N], rk[MAX_N], *hei;

    void get_sa() {
        static int wc[MAX_N], wp[MAX_N], rk_[MAX_N];
        int i, j, k = 26, m, *rkn = rk_, *rko = rk;
        for (i = 1; i <= N; i ++) wc[s[i] - 'a'] ++;
        for (i = 1; i <= k; i ++) wc[i] += wc[i - 1];
        for (i = N; i >= 1; i --) sa[wc[s[i] - 'a'] --] = i;
        for (i = 0; i <= k; i ++) wc[i] = 0;
        for (i = 1, k = 0; i <= N; i ++) rk[sa[i]] = k += s[sa[i]] != s[sa[i - 1]];
        for (m = 1; m < N && k < N; m <<= 1) {
            for (j = 1; j <= m; j ++) wp[j] = N - j + 1;
            for (i = 1; i <= N; i ++) if (sa[i] > m) wp[j ++] = sa[i] - m;
            for (i = 1; i <= N; i ++) wc[rko[i]] ++;
            for (i = 1; i <= k; i ++) wc[i] += wc[i - 1];
            for (i = N; i >= 1; i --) sa[wc[rko[wp[i]]] --] = wp[i];
            for (i = 0; i <= k; i ++) wc[i] = 0;
            for (i = 1, k = 0; i <= N; i ++) rkn[sa[i]] = k += rko[sa[i]] != rko[sa[i - 1]] || rko[sa[i] + m] != rko[sa[i - 1] + m];
            swap(rko, rkn);
        }
        if (rko != rk) for (i = 1; i <= N; i ++) rk[i] = rk_[i];
    }
    void get_hei(int ty) {
        hei = ty ? hei_[0] : hei_[20];
        for (int i = 1, k = 0; i <= N; i ++) {
            int j = sa[rk[i] - 1];
            for (k -= k > 0; s[i + k] == s[j + k]; k ++);
            hei[rk[i]] = k;
        }
        if (ty == 0) return; 
        for (int i = 2; i <= N; i ++) {
            lg2[i] = lg2[i >> 1] + 1;
        }
        for (int i = 1; i <= lg2[N]; i ++) {
            for (int j = 1; j + (1 << i) - 1 <= N; j ++) {
                hei_[i][j] = min(hei_[i - 1][j], hei_[i - 1][j + (1 << i - 1)]);
            }
        }
    }
    inline int jump_left(int i, int k) {
        k = max(k, 0);
        for (int j = lg2[i - 1]; j >= 0; j --) {
            if (i - (1 << j) >= 1 && hei_[j][i - (1 << j) + 1] >= k) {
                i -= 1 << j;
            }
        }
        return i;
    }
    inline int jump_right(int i, int k) {
        k = max(k, 0);
        if (i == N || hei[i + 1] < k) return i;
        for (int j = lg2[N - i + 1]; j >= 0; j --) {
            if (i + (1 << j) <= N && hei_[j][i + 1] >= k) {
                i += 1 << j;
            }
        }
        return i;
    }
} fr, bk;

namespace PlaneCounting {
    struct Event {
        long long x: 20, y: 20, i: 20;
        Event() {}
        inline void init(int x_, int y_, int i_) {
            x = x_, y = y_, i = i_;
        }
    } e[MAX_E], p[MAX_N];
    int E, ei[MAX_E], c[MAX_N];

    inline void add_query(int i, int xl, int xr, int yl, int yr) {
        xl --, yl --;
        e[++ E].init(xl, yl, i);
        e[++ E].init(xl, yr, -i);
        e[++ E].init(xr, yl, -i);
        e[++ E].init(xr, yr, i);
    }
    inline void bit__modify(int y, int d) {
        for (int j = y; j <= N; j += j & -j) c[j] += d;
    }
    inline int bit__query(int y) {
        int res = 0;
        for (int j = y; j >= 1; j -= j & -j) res += c[j];
        return res;
    }
    void run() {
        for (int x = 1, i = 1; x <= N; x ++) {
            if (fr.sa[x] <= N0) {
                p[i ++].init(x, bk.rk[N - M + 2 - fr.sa[x]], fr.sa[x]);
            }
        }
        for (int i = 1; i <= E; i ++) c[e[i].x] ++;
        for (int i = 1; i <= N; i ++) c[i] += c[i - 1];
        for (int i = E; i >= 1; i --) ei[c[e[i].x] --] = i;
        for (int i = 0; i <= N; i ++) c[i] = 0;
        for (int i = 1, jj = 1; jj <= E; jj ++) {
            int j = ei[jj];
            for (; i <= N0 && p[i].x <= e[j].x; i ++) {
                bit__modify(p[i].y, 1);
            }
            ans[abs(e[j].i)] += bit__query(e[j].y) * (e[j].i > 0 ? 1 : -1);
        }
        for (int i = 1; i <= N; i ++) c[i] = 0;
        for (int i = 1, jj = 1; i <= N0; i ++) {
            for (int j; jj <= E && e[j = ei[jj]].x < p[i].x; jj ++) {
                bit__modify(e[j].y + 1, e[j].i > 0 ? 1 : -1);
            }
            ans[p[i].i] += bit__query(p[i].y);
        }
    }
}

namespace UnionSection {
    int fath[MAX_N], siz[MAX_N], sec[MAX_N][2], pos[MAX_N], xy[MAX_N];

    int get_fath(int i) {
        return i == fath[i] ? i : fath[i] = get_fath(fath[i]);
    }
    inline bool cmp_by_fr_hei(int i, int j) {
        return fr.hei[i] > fr.hei[j] || fr.hei[i] == fr.hei[j] && i < j;
    }
    void run() {
        for (int i = 1; i <= N; i ++) fath[i] = i;
        for (int i = 1; i <= N; i ++) sec[i][0] = sec[i][1] = i;
        for (int i = 1; i <= N; i ++) siz[i] = 1;
        for (int i = 2; i <= N; i ++) pos[i] = i;
        sort(pos + 2, pos + 1 + N, cmp_by_fr_hei);
        for (int x = 1; x <= N; x ++) {
            if (fr.sa[x] <= N0) {
                xy[x] = bk.rk[N - M + 2 - fr.sa[x]];
            }
        }
        for (int kk = 2; kk <= N; kk ++) {
            int k = pos[kk], x = get_fath(k - 1), y = get_fath(k);
            if (siz[x] > siz[y]) swap(x, y);
            int yl = sec[y][0], yr = sec[y][1];
            for (int i = sec[x][0]; i <= sec[x][1]; i ++) {
                if (fr.sa[i] > N0) continue;
                int ii = bk.rk[N - M + 2 - fr.sa[i]];
                int iil = bk.jump_left(ii, M - 1 - fr.hei[k]);
                int iir = bk.jump_right(ii, M - 1 - fr.hei[k]);
                if (siz[y] <= 70) {
                    for (int j = yl; j <= yr; j ++) {
                        if (iil <= xy[j] && xy[j] <= iir) {
                            ans[fr.sa[i]] ++, ans[fr.sa[j]] ++;
                        }
                    }
                } else {
                    PlaneCounting::add_query(fr.sa[i], sec[y][0], sec[y][1], iil, iir);
                }
            }
            fath[x] = y, siz[y] += siz[x];
            sec[y][0] = min(sec[x][0], sec[y][0]);
            sec[y][1] = max(sec[x][1], sec[y][1]);
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    N0 = N - M + 1;
    scanf("%s", fr.s + 1);
    for (int i = 1; i <= N; i ++) bk.s[i] = fr.s[N - i + 1];
    fr.get_sa(), fr.get_hei(0);
    bk.get_sa(), bk.get_hei(1);
    UnionSection::run();
    PlaneCounting::run();
    for (int i = 1; i <= N0; i ++) {
        printf("%d%c", ans[i], i < N0 ? ' ' : '\n');
    }
    return 0;
}