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

const int MAX_SEG = 40000000;
const int MAX_N = 300000 + 5;

int N, M, Q;
struct SegmentNode {
    int ls, rs, cnt;
};
SegmentNode node[MAX_SEG];
int root[MAX_N], Root, total_node;
vector<i64> row_back[MAX_N];
i64 ans[MAX_N];

void segment_modify(int &i, int l, int r, int pos) {
    i = i ? i : ++ total_node;
    if (l == r) {
        node[i].cnt = 0;
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_modify(node[i].ls, l, mid, pos);
    } else {
        segment_modify(node[i].rs, mid + 1, r, pos);
    }
    node[i].cnt = (node[i].ls ? node[node[i].ls].cnt : mid - l + 1)
                + (node[i].rs ? node[node[i].rs].cnt : r - mid);
}

int segment_query(int i, int l, int r, int pos) {
    if (!i || l == r) {
        return l + pos - 1;
    }
    int mid = l + r >> 1;
    int cnt_ls = node[i].ls ? node[node[i].ls].cnt : mid - l + 1;
    if (pos <= cnt_ls) {
        return segment_query(node[i].ls, l, mid, pos);
    } else {
        return segment_query(node[i].rs, mid + 1, r, pos - cnt_ls);
    }
}

int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int x = read_int();
        int y = read_int();
        if (y != M) {
            int id = segment_query(root[x], 1, M + Q, y);
            segment_modify(root[x], 1, M + Q, id);
            ans[i] = id <= M - 1 ? (x - 1ll) * M + id : row_back[x][id - M];
            printf("%lld\n", ans[i]);
            int idc = segment_query(Root, 1, N + Q, x);
            segment_modify(Root, 1, N + Q, idc);
            row_back[x].push_back(idc <= N ? 1ll * idc * M : ans[idc - N]);
        } else {
            int idc = segment_query(Root, 1, N + Q, x);
            segment_modify(Root, 1, N + Q, idc);
            ans[i] = idc <= N ? 1ll * idc * M : ans[idc - N];
            printf("%lld\n", ans[i]);
        }
    }
    return 0;
}