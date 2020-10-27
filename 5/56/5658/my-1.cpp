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
const int MAX_SEG = 1 << 18 | 5;

int N, M, Root;
int a[MAX_N], tr_son[MAX_N], tr_bro[MAX_N];
int fath[MAX_N], dfn[MAX_N][2], dfn_, a_[MAX_N];
vector<int> son[MAX_N];
int node[MAX_SEG];

void dfs_init(int u) {
    dfn[u][0] = ++ dfn_;
    a_[dfn_] = a[u];
    for (int v = tr_son[u]; v; v = tr_bro[v]) {
        dfs_init(v);
    }
    dfn[u][1] = dfn_;
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i] = a_[l];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i] = min(node[i << 1], node[i << 1 | 1]);
    }
}
void segment_modify(int i, int l, int r, int pos, int val) {
    if (l == r) {
        node[i] = val;
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_modify(i << 1, l, mid, pos, val);
    } else {
        segment_modify(i << 1 | 1, mid + 1, r, pos, val);
    }
    node[i] = min(node[i << 1], node[i << 1 | 1]);
}
int segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i];
    }
    int mid = l + r >> 1, res = INT_MAX;
    if (ql <= mid) {
        res = segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res = min(res, segment_query(i << 1 | 1, mid + 1, r, ql, qr));
    }
    return res;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        fath[i] = read_int();
        a[i] = read_int();
        if (fath[i]) {
            tr_bro[i] = tr_son[fath[i]];
            tr_son[fath[i]] = i;
        } else {
            Root = i;
        }
    }
    for (int u = 1; u <= N; u ++) {
        for (int v = tr_son[u]; v; v = tr_bro[v]) {
            son[u].push_back(v);
        }
    }
    dfs_init(Root);
    segment_build(1, 1, N);
    while (M --) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        if (op == 'V') {
            int x = read_int();
            int y = read_int();
            segment_modify(1, 1, N, dfn[x][0], y);
        } else if (op == 'E') {
            Root = read_int();
        } else {
            int x = read_int(), res = INT_MAX;
            if (x == Root) {
                res = node[1];
            } else if (dfn[x][0] < dfn[Root][0] && dfn[Root][0] <= dfn[x][1]) {
                x = *-- upper_bound(son[x].begin(), son[x].end(), Root, [&] (int u, int v) {
                    return dfn[u][0] < dfn[v][0];
                });
                if (1 < dfn[x][0]) {
                    res = min(res, segment_query(1, 1, N, 1, dfn[x][0] - 1));
                }
                if (dfn[x][1] < N) {
                    res = min(res, segment_query(1, 1, N, dfn[x][1] + 1, N));
                }
            } else {
                res = segment_query(1, 1, N, dfn[x][0], dfn[x][1]);
            }
            printf("%d\n", res);
        }
    }
    return 0;
}