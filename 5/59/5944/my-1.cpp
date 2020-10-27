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
const int MAX_SEG = 4000000 + 5;

int N, A;
int a[MAX_N], ar[MAX_N], ans[MAX_N];
int trs[MAX_N], trb[MAX_N];
int root[MAX_N], total_node;
struct SegmentNode {
    int ls, rs, cnt;
} node[MAX_SEG];

void segment_merge(int &i, int i1, int i2, int l, int r) {
    if (!i1 || !i2) {
        i = i1 | i2;
        return;
    }
    i = ++ total_node;
    node[i].cnt = node[i1].cnt + node[i2].cnt;
    int mid = l + r >> 1;
    segment_merge(node[i].ls, node[i1].ls, node[i2].ls, l, mid);
    segment_merge(node[i].rs, node[i1].rs, node[i2].rs, mid + 1, r);
}
void segment_insert(int &i, int l, int r, int pos) {
    i = i ? i : ++ total_node;
    node[i].cnt ++;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_insert(node[i].ls, l, mid, pos);
    } else {
        segment_insert(node[i].rs, mid + 1, r, pos);
    }
}
int segment_query(int i, int l, int r, int ql, int qr) {
    if (!i || ql <= l && r <= qr) {
        return node[i].cnt;
    }
    int mid = l + r >> 1, res = 0;
    if (ql <= mid) {
        res += segment_query(node[i].ls, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query(node[i].rs, mid + 1, r, ql, qr);
    }
    return res;
}

void dfs(int u) {
    for (int v = trs[u]; v; v = trb[v]) {
        dfs(v);
        segment_merge(root[u], root[u], root[v], 1, N);
    }
    ans[u] = segment_query(root[u], 1, N, a[u] + 1, N);
    segment_insert(root[u], 1, N, a[u]);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        ar[i] = a[i] = read_int();
    }
    sort(ar + 1, ar + 1 + N);
    A = unique(ar + 1, ar + 1 + N) - ar - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(ar + 1, ar + 1 + A, a[i]) - ar;
    }
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        trb[i] = trs[fa];
        trs[fa] = i;
    }
    dfs(1);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}