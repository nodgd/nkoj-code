#include <stdio.h>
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

typedef long long i64;

const int MAX_N = 500 + 5;

int N, Q;
struct River {
    int l, h, a;
    int n, son[MAX_N];
} r[MAX_N];
int vis[MAX_N], vis_;
i64 ans;

void solve(int k, int f, int t) {
    vis[k] = vis_;
    ans += min(t, r[k].l - f) * 3 + min(t, f * 3);
    int x = r[k].h, dt = r[k].l - f;
    if (x && vis[x] != vis_ && dt < t) {
        solve(x, r[k].a, t - dt);
    }
    for (int i = 1; i <= r[k].n; i ++) {
        x = r[k].son[i];
        if (vis[x] != vis_) {
            dt = r[x].a >= f ? r[x].a - f : (f - r[x].a) * 3;
            if (dt < t) {
                solve(x, r[x].l, t - dt);
            }
        }
    }
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        r[i].l = read_int();
        int j = r[i].h = read_int();
        r[i].a = read_int();
        if (j) {
            r[j].son[++ r[j].n] = i;
        }
    }
    int K = read_int();
    for (int i = 1; i <= Q; i ++) {
        int F = read_int();
        int T = read_int();
        vis_ = i;
        ans = 0;
        solve(K, F, T);
        printf("%lld\n", ans);
        K = ans % N + 1;
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}