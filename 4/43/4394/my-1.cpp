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

const int MAX_SEG = 20000000;

int Q, N;
struct SegmentNode {
    int ls, rs, lazy;
};
SegmentNode node[MAX_SEG];
int Root, total_node;

void segment_add(int &i, int l, int r, int ml, int mr, int mv) {
    i = i ? i : ++ total_node;
    if (ml <= l && r <= mr) {
        node[i].lazy = max(node[i].lazy, mv);
        return;
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_add(node[i].ls, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_add(node[i].rs, mid + 1, r, ml, mr, mv);
    }
}

i64 segment_query(int i, int l, int r, int v) {
    v = max(v, node[i].lazy);
    if (!i || l == r) {
        return 1ll * v * (r - l + 1);
    }
    int mid = l + r >> 1;
    return segment_query(node[i].ls, l, mid, v) 
        +  segment_query(node[i].rs, mid + 1, r, v);
}

int main() {
    Q = read_int();
    N = 1000000000;
    for (int i = 1; i <= Q; i ++) {
        int l = read_int();
        int r = read_int() - 1;
        int v = read_int();
        if (l <= r) {
            segment_add(Root, 1, N, l, r, v);
        }
    }
    i64 res = segment_query(Root, 1, N, 0);
    printf("%lld\n", res);
    return 0;
}