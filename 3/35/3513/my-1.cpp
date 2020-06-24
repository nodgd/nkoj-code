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

const int MAX_N = 100000 + 5;

int N, ans[MAX_N];
struct Edge {
    int y, next;
};
struct Tree {
    int elast[MAX_N];
    Edge e[MAX_N << 1];
    int siz[MAX_N], msiz[MAX_N], gc;
    int next[MAX_N << 1];
    int son[MAX_N], sop[MAX_N], n;
    void read() {
        for (int i = 1, j = 2; i < N; i ++) {
            int x = read_int();
            int y = read_int();
            e[j].y = y;
            e[j].next = elast[x];
            elast[x] = j ++;
            e[j].y = x;
            e[j].next = elast[y];
            elast[y] = j ++;
        }
    }
    void dfs_find_gc(int u, int fa) {
        siz[u] = 1;
        msiz[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (v != fa) {
                dfs_find_gc(v, u);
                siz[u] += siz[v];
                msiz[u] = max(msiz[u], siz[v]);
            }
        }
        msiz[u] = max(msiz[u], N - siz[u]);
        gc = msiz[u] << 1 <= N ? u : gc;
    }
    void split_sort(int l, int r) {
        if (l >= r) {
            return;
        }
        static int tmp[MAX_N][2];
        int cx = 0, c0 = 0, c1 = 0;
        for (int i = l; i <= r; i ++) {
            cx += !sop[i];
            c0 += sop[i] && (~sop[i] & 1);
            c1 += sop[i] && (sop[i] & 1);
        }
        int px = l, p0 = l + cx, p1 = l + cx + c0;
        for (int i = l; i <= r; i ++) {
            if (!sop[i]) {
                tmp[px][0] = son[i];
                tmp[px][1] = sop[i];
                px ++;
            } else if (~sop[i] & 1) {
                tmp[p0][0] = son[i];
                tmp[p0][1] = sop[i];
                p0 ++;
            } else {
                tmp[p1][0] = son[i];
                tmp[p1][1] = sop[i];
                p1 ++;
            }
        }
        for (int i = l; i <= r; i ++) {
            son[i] = tmp[i][0];
            sop[i] = next[tmp[i][1]];
        }
        split_sort(l + cx, l + cx + c0 - 1);
        split_sort(l + cx + c0, r);
    }
    void dfs_sort(int u, int fa) {
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (v != fa) {
                dfs_sort(v, u);
            }
        }
        n = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (v != fa) {
                son[++ n] = v;
                sop[n] = next[v << 1];
            }
        }
        split_sort(1, n);
        int p = u << 1;
        for (int i = 1; i <= n; i ++) {
            int v = son[i];
            next[p] = v << 1;
            p = v << 1 | 1;
        }
        next[p] = u << 1 | 1;
        next[u << 1 | 1] = 0;
    }
    void init() {
        dfs_find_gc(1, 0);
        dfs_sort(gc, 0);
    }
    bool init_another() {
        for (int j = elast[gc]; j; j = e[j].next) {
            int v = e[j].y;
            int sz = siz[v] < siz[gc] ? siz[v] : n - siz[gc];
            if (sz << 1 == N) {
                gc = v;
                dfs_sort(gc, 0);
                return true;
            }
        }
        return false;
    }
} tr0, tr1;

bool tree_compare() {
    int p0 = tr0.gc << 1;
    int p1 = tr1.gc << 1;
    for (int i = 1; i <= N << 1; i ++) {
        if ((p0 & 1) != (p1 & 1)) {
            return false;
        }
        ans[p0 >> 1] = p1 >> 1;
        p0 = tr0.next[p0];
        p1 = tr1.next[p1];
    }
    return true;
}

int main() {
    N = read_int();
    tr0.read();
    tr0.init();
    tr1.read();
    tr1.init();
    if (tree_compare() || tr1.init_another() && tree_compare()) {
        printf("YES\n");
        for (int i = 1; i <= N; i ++) {
            printf("%d%c", ans[i], i < N ? ' ' : '\n');
        }
    } else {
        printf("NO\n");
    }
    return 0;
}