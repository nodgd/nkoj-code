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

const int MAX_N = 200000 + 5;
const int MAX_SEG = 4000000 + 5;

int N, A, Q;
int a[MAX_N];
int root[MAX_N], total_node;
struct SegmentNode {
    int ls, rs, cnt;
} node[MAX_SEG];

void segment_insert(int &i, int l, int r, int val) {
    node[++ total_node] = node[i];
    node[i = total_node].cnt ++;
    if (l == r) return;
    int mid = l + r >> 1;
    if (val <= mid) {
        segment_insert(node[i].ls, l, mid, val);
    } else {
        segment_insert(node[i].rs, mid + 1, r, val);
    }
}
int segment_query(int i, int j, int l, int r, int cnt_ov) {
    if (l == r) return l;
    int mid = l + r >> 1;
    int cnt_r = node[node[j].rs].cnt - node[node[i].rs].cnt;
    if (mid + 1 <= cnt_r + cnt_ov) {
        return segment_query(node[i].rs, node[j].rs, mid + 1, r, cnt_ov);
    } else {
        return segment_query(node[i].ls, node[j].ls, l, mid, cnt_ov + cnt_r);
    }
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = max(A, a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        root[i] = root[i - 1];
        segment_insert(root[i], 1, A, a[i]);
    }
    for (; Q --; ) {
        int l = read_int() - 1, r = read_int();
        int res = segment_query(root[l], root[r], 1, A, 0);
        printf("%d\n", res);
    }
    return 0;
}