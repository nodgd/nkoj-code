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

const int MAX_N = 200000 + 5;
const int V = 1e9;
const int MAX_SEG = 8e6 + 5;

int N, M, a[MAX_N];
int root, total_node;
struct SegmentNode {
    int ls, rs, cnt;
    i64 sum;
} node[MAX_SEG];

void segment_modify(int &i, int l, int r, int pos, int val) {
    i = i ? i : ++ total_node;
    node[i].cnt += val;
    node[i].sum += 1ll * val * pos;
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_modify(node[i].ls, l, mid, pos, val);
    } else {
        segment_modify(node[i].rs, mid + 1, r, pos, val);
    }
}
int segment_query_cnt(int i, int l, int r, int ql, int qr) {
    if (!i || ql <= l && r <= qr) {
        return node[i].cnt;
    }
    int mid = l + r >> 1, res = 0;
    if (ql <= mid) {
        res += segment_query_cnt(node[i].ls, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query_cnt(node[i].rs, mid + 1, r, ql, qr);
    }
    return res;
}
i64 segment_query_sum(int i, int l, int r, int ql, int qr) {
    if (!i || ql <= l && r <= qr) {
        return node[i].sum;
    }
    int mid = l + r >> 1;
    i64 res = 0;
    if (ql <= mid) {
        res += segment_query_sum(node[i].ls, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query_sum(node[i].rs, mid + 1, r, ql, qr);
    }
    return res;
}

int main() {
    N = read_int();
    M = read_int();
    while (M --) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        int x = read_int();
        int y = read_int();
        if (op == 'U') {
            segment_modify(root, 0, V, a[x], -1);
            segment_modify(root, 0, V, a[x] = y, 1);
        } else {
            int cnt = segment_query_cnt(root, 0, V, y, V);
            i64 sum = segment_query_sum(root, 0, V, 0, max(0, y - 1));
            if (cnt >= x || sum >= 1ll * (x - cnt) * y) {
                printf("TAK\n");
            } else {
                printf("NIE\n");
            }
        }
    }
    return 0;
}