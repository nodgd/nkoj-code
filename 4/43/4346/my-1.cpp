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
const int MAX_SEG = 3000000 + 5;

int N, Q;
int q[MAX_N][3];
int E, ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int dfn[MAX_N][2], dfn_;
int fath[MAX_N], siz[MAX_N];

int root[MAX_N], total_node;
struct SegmentNode {
    int cnt, ls, rs;
} node[MAX_SEG];

void add_edge(int x, int y) {
    ey[++ E] = y;
    enext[E] = elast[x];
    elast[x] = E;
    ey[++ E] = x;
    enext[E] = elast[y];
    elast[y] = E;
}
void dfs(int u, int fa) {
    dfn[u][0] = ++ dfn_;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dfs(v, u);
        }
    }
    dfn[u][1] = dfn_;
}
int get_fath(int u) {
    return fath[u] == u ? u : fath[u] = get_fath(fath[u]);
}

void segment_modify(int &i, int l, int r, int mp, int mv) {
    i = i ? i : ++ total_node;
    node[i].cnt += mv;
    if (l == r) return;
    int mid = l + r >> 1;
    if (mp <= mid) {
        segment_modify(node[i].ls, l, mid, mp, mv);
    } else {
        segment_modify(node[i].rs, mid + 1, r, mp, mv);
    }
}
void segment_merge(int &i, int j, int l, int r) {
    if (!i || !j) {
        i |= j;
        return;
    }
    node[i].cnt += node[j].cnt;
    int mid = l + r >> 1;
    segment_merge(node[i].ls, node[j].ls, l, mid);
    segment_merge(node[i].rs, node[j].rs, mid + 1, r);
}
int qres;
void segment_query(int i, int l, int r, int ql, int qr) {
    if (!i || ql <= l && r <= qr) {
        qres += node[i].cnt;
        return;
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(node[i].ls, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query(node[i].rs, mid + 1, r, ql, qr);
    }
}


int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        q[i][0] = op;
        q[i][1] = read_int();
        q[i][2] = read_int();
        if (op == 'A') {
            add_edge(q[i][1], q[i][2]);
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (!dfn[i][0]) {
            dfs(i, 0);
        }
    }
    for (int i = 1; i <= N; i ++) {
        segment_modify(root[i], 1, N, dfn[i][0], 1);
        fath[i] = i, siz[i] = 1;
    }
    for (int i = 1; i <= Q; i ++) {
        int x = q[i][1], y = q[i][2];
        if (q[i][0] == 'A') {
            x = get_fath(x);
            y = get_fath(y);
            fath[x] = y, siz[y] += siz[x];
            segment_merge(root[y], root[x], 1, N);
        } else {
            if (dfn[x][0] < dfn[y][0]) swap(x, y);
            y = get_fath(y);
            qres = 0;
            segment_query(root[y], 1, N, dfn[x][0], dfn[x][1]);
            printf("%lld\n", 1ll * qres * (siz[y] - qres));
        }
    }
    return 0;
}