#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 300000 + 5;

int N, M, K;
long long f[MAX_N], cf[MAX_N];
int si[MAX_N][2];
int cw[MAX_N], ans[MAX_N], ci[MAX_N], ci_[MAX_N];
int sa[MAX_N], sa_[MAX_N];
struct Rain {
    int l, r, a;
} ra[MAX_N];

void solve(int ra_l, int ra_r, int sa_l, int sa_r, int co_l, int co_r) {
    if (co_l > co_r) {
        return;
    } else if (sa_l > sa_r || co_l > co_r) {
        for (int i = co_l; i <= co_r; i ++) {
            ans[ci[i]] = ra_r;
        }
    } else if (ra_l == ra_r) {
        for (int i = co_l; i <= co_r; i ++) {
            ans[ci[i]] = ra_l;
        }
    } else {
        int ra_mid = ra_l + ra_r >> 1;
        for (int i = ra_l; i <= ra_mid; i ++) {
            if (ra[i].l <= ra[i].r) {
                f[ra[i].l] += ra[i].a;
                f[ra[i].r + 1] -= ra[i].a;
            } else {
                f[sa_l] += ra[i].a;
                f[ra[i].r + 1] -= ra[i].a;
                f[ra[i].l] += ra[i].a;
                f[sa_r + 1] -= ra[i].a;
            }
        }
        for (int i = sa_l + 1; i <= sa_r + 1; i ++) {
            f[i] += f[i - 1];
        }
        for (int i = sa_l; i <= sa_r; i ++) {
            cf[sa[i]] += f[i];
            cf[sa[i]] = cf[sa[i]] > 2e9 ? 2e9 : cf[sa[i]];
            f[i] = 0;
        }
        int sa_mid = sa_l - 1;
        for (int i = sa_l, &j = sa_mid; i <= sa_r; i ++) {
            if (cw[sa[i]] <= cf[sa[i]]) {
                sa_[++ j] = sa[i];
                si[i][0] = j;
                si[i][1] = j;
            } else {
                si[i][0] = j + 1;
                si[i][1] = j;
            }
        }
        for (int i = ra_l; i <= ra_mid; i ++) {
            int tl = si[ra[i].l][0];
            int tr = si[ra[i].r][1];
            if (ra[i].l <= ra[i].r && tl > tr || tl > sa_mid && tr < sa_l) {
                ra[i].a = 0;
            } else if (ra[i].l > ra[i].r) {
                tl = tl > sa_mid ? sa_l : tl;
                tr = tr < sa_l ? sa_mid : tr;
            }
            ra[i].l = tl;
            ra[i].r = tr;
        }
        int co_mid = co_l - 1;
        for (int i = co_l, &j = co_mid; i <= co_r; i ++) {
            if (cw[ci[i]] <= cf[ci[i]]) {
                ci_[++ j] = ci[i];
            }
        }
        for (int i = sa_l, j = sa_mid; i <= sa_r; i ++) {
            if (cw[sa[i]] > cf[sa[i]]) {
                sa_[++ j] = sa[i];
                si[i][0] = j;
                si[i][1] = j;
            } else {
                si[i][0] = j + 1;
                si[i][1] = j;
            }
        }
        for (int i = ra_mid + 1; i <= ra_r; i ++) {
            int tl = si[ra[i].l][0];
            int tr = si[ra[i].r][1];
            if (ra[i].l <= ra[i].r && tl > tr || tl > sa_r && tr < sa_mid + 1) {
                ra[i].a = 0;
            } else if (ra[i].l > ra[i].r) {
                tl = tl > sa_r ? sa_mid + 1 : tl;
                tr = tr < sa_mid + 1 ? sa_r : tr;
            }
            ra[i].l = tl;
            ra[i].r = tr;
        }
        for (int i = co_l, j = co_mid; i <= co_r; i ++) {
            if (cw[ci[i]] > cf[ci[i]]) {
                cw[ci[i]] -= cf[ci[i]];
                ci_[++ j] = ci[i];
            }
            cf[ci[i]] = 0;
        }
        for (int i = sa_l; i <= sa_r; i ++) {
            sa[i] = sa_[i];
        }
        for (int i = co_l; i <= co_r; i ++) {
            ci[i] = ci_[i];
        }
        solve(ra_l, ra_mid, sa_l, sa_mid, co_l, co_mid);
        solve(ra_mid + 1, ra_r, sa_mid + 1, sa_r, co_mid + 1, co_r);
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        sa[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        cw[i] = read_int();
        ci[i] = i;
    }
    K = read_int();
    for (int i = 1; i <= K; i ++) {
        ra[i].l = read_int();
        ra[i].r = read_int();
        ra[i].a = read_int();
    }
    solve(1, K + 1, 1, M, 1, N);
    for (int i = 1; i <= N; i ++) {
        if (ans[i] <= K) {
            printf("%d\n", ans[i]);
        } else {
            printf("NIE\n");
        }
    }
    return 0;
}
