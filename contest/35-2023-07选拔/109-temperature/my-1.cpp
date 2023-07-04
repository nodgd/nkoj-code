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
const int MAX_SEG = 8000000 + 5;

int N, M, V;
int val[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int LG, fa[MAX_N][20], dep[MAX_N];
int root[MAX_N], total;
struct SegmentNode {
    int cnt, ls, rs;
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_insert(int &i, int l, int r, int p) {
    node[++ total] = node[i], node[i = total].cnt ++;
    if (l < r) p <= mid ?
    segment_insert(node[i].ls, l, mid, p) :
    segment_insert(node[i].rs, mid + 1, r, p);
}
void segment_merge(int &i, int j, int l, int r) {
    if (!i || !j) return (void)(i |= j);
    node[++ total] = node[i], node[i = total].cnt += node[j].cnt;
    segment_merge(node[i].ls, node[j].ls, l, mid);
    segment_merge(node[i].rs, node[j].rs, mid + 1, r);
}
int segment_query(int i, int l, int r, int ql, int qr) {
    return ql <= l && r <= qr ? node[i].cnt :
    (ql <= mid ? segment_query(node[i].ls, l, mid, ql, qr) : 0) +
    (qr > mid ? segment_query(node[i].rs, mid + 1, r, ql, qr) : 0);
}
#undef mid

void dfs_init(int u, int fa_) {
    fa[u][0] = fa_, dep[u] = dep[fa_] + 1;
    for (int j = 1; ; j ++) {
        fa[u][j] = fa[fa[u][j - 1]][j - 1];
        if (!fa[u][j]) break;
        LG = max(LG, j);
    }
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa_) {
            dfs_init(v, u);
            segment_merge(root[u], root[v], 1, N);
        }
    }
    segment_insert(root[u], 1, V, val[u]);
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        val[i] = read_int();
        V = max(V, val[i]);
    }
    dfs_init(1, 0);
    for (M = read_int(); M --; ) {
        int x = read_int(), l = read_int(), r = read_int(), ans = 0;
        if (l <= val[x] && val[x] <= r) {
            for (int j = LG, y; j >= 0; j --) {
                if ((y = fa[x][j]) && val[y] <= r) {
                    x = y;
                }
            }
            ans += segment_query(root[x], 1, V, l, r);
        }
        printf("%d\n", ans);
    }
    return 0;
}