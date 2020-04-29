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

const int MAX_N = 16000 + 5;
const int MAX_M = 40000 + 5;
const int MAX_SEG = 10000000 + 5;

int N, M;
int ex[MAX_M], ey[MAX_M], enext[MAX_M], elast[MAX_N];
int onext[MAX_M], olast[MAX_N];
int dfn_, dfn[MAX_N], low[MAX_N], SCC, scc[MAX_N];
int st[MAX_N], st_top, in_st[MAX_N];
int ans[MAX_N], ans_;
int root[MAX_N], total_node;
struct SegmentNode {
    int cnt, son[2];
} node[MAX_SEG];

void add_edge(int &j, int x, int y) {
    ex[j] = x;
    ey[j] = y;
    enext[j] = elast[x];
    elast[x] = j ++;
}
void dfs_tarjan(int u) {
    low[u] = dfn[u] = ++ dfn_;
    in_st[u] = 1;
    st[st_top ++] = u;
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (!dfn[v]) {
            dfs_tarjan(v);
            low[u] = min(low[u], low[v]);
        } else if (in_st[v]) {
            low[u] = min(low[u], dfn[v]);
        }
    }
    if (dfn[u] == low[u]) {
        SCC ++;
        do {
            int v = st[-- st_top];
            scc[v] = SCC;
            in_st[v] = 0;
        } while (st[st_top] != u);
    }
}

void segment_insert(int &i, int l, int r, int pos) {
    int j = ++ total_node;
    node[j] = node[i];
    i = j;
    if (l == r) {
        node[j].cnt = 1;
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_insert(node[j].son[0], l, mid, pos);
    } else {
        segment_insert(node[j].son[1], mid + 1, r, pos);
    }
    node[j].cnt = node[node[j].son[0]].cnt + node[node[j].son[1]].cnt;
}
int segment_merge(int i1, int i2, int l, int r) {
    if (!i1 || !i2 || i1 == i2) {
        return i1 | i2;
    } else if (node[i1].cnt == r - l + 1) {
        return i1;
    } else if (node[i2].cnt == r - l + 1) {
        return i2;
    }
    int j = ++ total_node;
    if (l == r) {
        node[j].cnt = node[i1].cnt | node[i2].cnt;
        return j;
    }
    int mid = l + r >> 1;
    node[j].son[0] = segment_merge(node[i1].son[0], node[i2].son[0], l, mid);
    node[j].son[1] = segment_merge(node[i1].son[1], node[i2].son[1], mid + 1, r);
    node[j].cnt = node[node[j].son[0]].cnt + node[node[j].son[1]].cnt;
    return j;
}
int segment_query(int i, int l, int r, int pos) {
    if (!i || l == r) {
        return node[i].cnt;
    } else if (node[i].cnt == r - l + 1) {
        return 1;
    } else if (node[i].cnt == 0) {
        return 0;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        return segment_query(node[i].son[0], l, mid, pos);
    } else {
        return segment_query(node[i].son[1], mid + 1, r, pos);
    }
}

void dfs_forward(int u) {
    ans[u] = 1;
    for (int j = elast[u]; j; j = enext[j]) {
        if (!ans[ey[j]]) {
            dfs_forward(ey[j]);
        }
    }
}
void dfs_backward(int u) {
    ans[u] = -1;
    for (int j = olast[u]; j; j = onext[j]) {
        if (!ans[ex[j]]) {
            dfs_backward(ex[j]);
        }
    }
}

bool twosat() {
    for (int i = 1; i <= N << 1; i ++) {
        if (!dfn[i]) {
            dfs_tarjan(i);
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (scc[i * 2 - 1] == scc[i * 2]) {
            return false;
        }
    }
    for (int i = 1; i <= N << 1; i ++) {
        elast[i] = 0;
    }
    for (int j = 1; j <= M << 1; j ++) {
        ex[j] = scc[ex[j]];
        ey[j] = scc[ey[j]];
        if (ex[j] != ey[j]) {
            enext[j] = elast[ex[j]];
            elast[ex[j]] = j;
            onext[j] = olast[ey[j]];
            olast[ey[j]] = j;
        }
    }
    for (int u = 1; u <= SCC; u ++) {
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            root[u] = segment_merge(root[u], root[v], 1, N << 1);
        }
        segment_insert(root[u], 1, N << 1, u);
    }
    for (int i = 1; i <= N; i ++) {
        int x = scc[i * 2 - 1];
        int y = scc[i * 2];
        if (ans[x] || ans[y]) {
            ans[x] = ans[x] ? ans[x] : -ans[y];
            ans[y] = ans[y] ? ans[y] : -ans[x];
        } else {
            if (!segment_query(root[x], 1, N << 1, y)) {
                dfs_forward(x);
                dfs_backward(y);
            } else {
                dfs_forward(y);
                dfs_backward(x);
            }
        }
    }
    return true;
} 

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        add_edge(j, x, y & 1 ? y + 1 : y - 1);
        add_edge(j, y, x & 1 ? x + 1 : x - 1);
    }
    if (twosat()) {
        for (int i = 1; i <= N << 1; i ++) {
            if (ans[scc[i]] == 1) {
                printf("%d\n", i);
            }
        }
    } else {
        printf("NIE\n");
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}