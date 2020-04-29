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

typedef unsigned int u32;

const int MAX_N = 100000 + 5;
const int MAX_M = 300000 + 5;
const int MAX_SEG = 40000000 + 5;

int N, M;
int vis[MAX_N], id[MAX_N], n;
int ehead[MAX_N], ans[MAX_M];
struct Edge {
    int x, y, id;
    bool operator < (const Edge &e) const {
        return x < e.x || x == e.x && y < e.y;
    }
} e[MAX_M];

int root[MAX_N], total_node;
int r0[MAX_M], r1[MAX_M];
struct SegmentNode {
    u32 ls : 31;
    u32 rs : 31;
    u32 full : 1;
} node[MAX_SEG];

int segment_insert(int i, int l, int r, int pos) {
    if (node[i].full) {
        return i;
    }
    int j = ++ total_node;
    node[j] = node[i];
    if (l == r) {
        node[j].full = 1;
    } else {
        int mid = l + r >> 1;
        if (pos <= mid) {
            node[j].ls = segment_insert(node[j].ls, l, mid, pos);
        } else {
            node[j].rs = segment_insert(node[j].rs, mid + 1, r, pos);
        }
        node[j].full = node[node[j].ls].full & node[node[j].rs].full;
    }
    return j;
}
int segment_merge(int i0, int i1, int l, int r) {
    if (!i0 || !i1 || i0 == i1) {
        return i0 | i1;
    } else if (node[i0].full) {
        return i0;
    } else if (node[i1].full) {
        return i1;
    }
    int j = ++ total_node;
    int mid = l + r >> 1;
    node[j].ls = segment_merge(node[i0].ls, node[i1].ls, l, mid);
    node[j].rs = segment_merge(node[i0].rs, node[i1].rs, mid + 1, r);
    node[j].full = node[node[j].ls].full & node[node[j].rs].full;
    return j;
}
int segment_query(int i0, int i1, int l, int r, int pos) {
    if (!i0 && !i1) {
        return 0;
    } else if (node[i0].full || node[i1].full) {
        return 1;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        return segment_query(node[i0].ls, node[i1].ls, l, mid, pos);
    } else {
        return segment_query(node[i0].rs, node[i1].rs, mid + 1, r, pos);
    }
}
void segment_debug(int i, int l, int r) {
    if (l == r) {
        printf("%d", node[i].full);
    } else {
        int mid = l + r >> 1;
        segment_debug(node[i].ls, l, mid);
        segment_debug(node[i].rs, mid + 1, r);
    }
}

void dfs(int u) {
    vis[u] = 1;
    for (int j = ehead[u]; j < ehead[u + 1]; j ++) {
        if (!vis[e[j].y]) {
            dfs(e[j].y);
        }
    }
    id[u] = ++ n;
    r0[ehead[u] - 1] = 0;
    for (int j = ehead[u]; j < ehead[u + 1]; j ++) {
        r0[j] = segment_merge(r0[j - 1], root[e[j].y], 1, N);
    }
    int tot = total_node;
    r1[ehead[u + 1]] = 0;
    for (int j = ehead[u + 1] - 1; j >= ehead[u]; j --) {
        r1[j] = segment_merge(r1[j + 1], root[e[j].y], 1, N);
        ans[e[j].id] = segment_query(r0[j - 1], r1[j + 1], 1, N, id[e[j].y]);
    }
    total_node = tot;
    root[u] = segment_insert(r0[ehead[u + 1] - 1], 1, N, id[u]);
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int();
        e[i].y = read_int();
        e[i].id = i;
    }
    sort(e + 1, e + 1 + M);
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; j <= M && e[j].x < i; j ++);
        ehead[i] = j;
    }
    ehead[N + 1] = M + 1;
    for (int i = 1; i <= N; i ++) {
        if (!vis[i]) {
            dfs(i);
        }
    }
    for (int i = 1; i <= M; i ++) {
        printf(ans[i] ? "Yes\n" : "No\n");
    }
    fprintf(stderr, "clock=%d, total_node=%d\n", clock(), total_node);
    return 0;
}