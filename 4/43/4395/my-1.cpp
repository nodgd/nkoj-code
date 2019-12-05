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

const int MAX_SEG = 20000000;

int N, Q;
struct SegmentNode {
    int ls, rs, max, lazy;
};
SegmentNode node[MAX_SEG];
int Root, total_node;

inline void segment_update(int i) {
    node[i].max = max(node[node[i].ls].max, node[node[i].rs].max) + node[i].lazy;
}

void segment_add(int &i, int l, int r, int ml, int mr, int mv) {
    i = i ? i : ++ total_node;
    if (ml <= l && r <= mr) {
        node[i].max += mv;
        node[i].lazy += mv;
        return;
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_add(node[i].ls, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_add(node[i].rs, mid + 1, r, ml, mr, mv);
    }
    segment_update(i);
}

int segment_query(int i, int l, int r, int ql, int qr) {
    if (!i || ql <= l && r <= qr) {
        return node[i].max;
    }
    int mid = l + r >> 1;
    int res = 0;
    if (ql <= mid) {
        res = max(res, segment_query(node[i].ls, l, mid, ql, qr));
    }
    if (mid + 1 <= qr) {
        res = max(res, segment_query(node[i].rs, mid + 1, r, ql, qr));
    }
    return res + node[i].lazy;
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        if (op == 1) {
            int v = read_int();
            segment_add(Root, 1, N, l, r, v);
        } else {
            int res = segment_query(Root, 1, N, l, r);
            printf("%d\n", res);
        }
    }
    return 0;
}