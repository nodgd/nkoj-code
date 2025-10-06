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

const int MAX_N = 500000 + 5;
const int V = (1 << 15) - 1;

int T, N, ans;
struct Gift {
    int a, b;
    bool operator < (const Gift &t) const {
        return a < t.a;
    }
} g[MAX_N], g_[MAX_N];
int id[MAX_N], id_[MAX_N], gl[MAX_N], gr[MAX_N], gg[MAX_N], cnt[V + 5];

int main() {
    for (T = read_int(); T --; ) {
        N = read_int();
        for (int i = 1; i <= N; i ++) {
            g_[i].a = read_int();
            g_[i].b = read_int();
            id[i] = i, gg[i] = 0;
        }

        if (N <= 1e4) {
            for (int i = 1; i <= N; i ++) g[i] = g_[i];
            sort(g + 1, g + 1 + N);
            sort(id + 1, id + 1 + N, [] (int i, int j) {
                return g[i].b < g[j].b;
            });
        } else {
            for (int i = 1; i <= N; i ++) cnt[g_[i].a & V] ++;
            for (int i = 1; i <= V; i ++) cnt[i] += cnt[i - 1];
            for (int i = N; i >= 1; i --) id[cnt[g_[i].a & V] --] = i;
            for (int i = 0; i <= V; i ++) cnt[i] = 0;
            for (int i = 1; i <= N; i ++) cnt[g_[i].a >> 15] ++;
            for (int i = 1; i <= V; i ++) cnt[i] += cnt[i - 1];
            for (int i = N; i >= 1; i --) g[cnt[g_[id[i]].a >> 15] --] = g_[id[i]];
            for (int i = 0; i <= V; i ++) cnt[i] = 0;

            for (int i = 1; i <= N; i ++) cnt[g[i].b & V] ++;
            for (int i = 1; i <= V; i ++) cnt[i] += cnt[i - 1];
            for (int i = N; i >= 1; i --) id_[cnt[g[i].b & V] --] = i;
            for (int i = 0; i <= V; i ++) cnt[i] = 0;
            for (int i = 1; i <= N; i ++) cnt[g[i].b >> 15] ++;
            for (int i = 1; i <= V; i ++) cnt[i] += cnt[i - 1];
            for (int i = N; i >= 1; i --) id[cnt[g[id_[i]].b >> 15] --] = id_[i];
            for (int i = 0; i <= V; i ++) cnt[i] = 0;
        }

        id[0] = id[N + 1] = 0;
        gr[0] = id[1], gl[0] = id[N];
        for (int i = 1; i <= N; i ++) {
            gl[id[i]] = id[i - 1];
            gr[id[i]] = id[i + 1];
        }

        int k = id[N], bm = 0;
        ans = 1e9 + 1;
        for (int i = N; i >= 1; i --) {
            if (k == i) k = gl[k];
            gr[gl[i]] = gr[i], gl[gr[i]] = gl[i];
            if (i < N) ans = min(ans, abs(g[i].a - bm));
            for (; k && g[i].a < g[k].b; k = gl[k]);
            if (gr[k]) ans = min(ans, abs(g[i].a - max(g[gr[k]].b, bm)));
            if (k) ans = min(ans, abs(g[i].a - max(g[k].b, bm)));
            bm = max(bm, g[i].b);
        }
        printf("%d\n", ans);
    }
    return 0;
}