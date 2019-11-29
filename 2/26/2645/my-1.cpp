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

const int MAX_SEG = 1 << 18 | 5;

int N, M;
struct SegmentNode {
    int ml, mr, m0, m1, sum, lazy;
};
SegmentNode node[MAX_SEG];

inline void segment_update(int i, int l, int r) {
    int ls = i << 1;
    int rs = i << 1 | 1;
    int mid = l + r >> 1;
    node[i].ml = (node[ls].ml & 0xfffff) == mid - l + 1 && node[ls].ml >> 20 == node[rs].ml >> 20 ? node[rs].ml + mid - l + 1 : node[ls].ml;
    node[i].mr = (node[rs].ml & 0xfffff) == r - mid && node[rs].mr >> 20 == node[ls].mr >> 20 ? node[ls].mr + r - mid : node[rs].mr;
    node[i].m0 = max(max(node[ls].m0, node[rs].m0), ~node[ls].mr >> 20 & ~node[rs].ml >> 20 & 1 ? node[ls].mr + node[rs].ml : 0);
    node[i].m1 = max(max(node[ls].m1, node[rs].m1), node[ls].mr >> 20 & node[rs].ml >> 20 & 1 ? node[ls].mr + node[rs].ml & 0xfffff : 0);
    node[i].sum = node[ls].sum + node[rs].sum;
}

inline void segment_pushdown(int i, int l, int r) {
    int ls = i << 1;
    int rs = i << 1 | 1;
    int mid = l + r >> 1;
    int lz = node[i].lazy;
    node[i].lazy = 3;
    if (lz == 2) {
        node[ls].ml ^= 1 << 20;
        node[ls].mr ^= 1 << 20;
        swap(node[ls].m0, node[ls].m1);
        node[ls].sum = mid - l + 1 - node[ls].sum;
        node[ls].lazy ^= 1;
        node[rs].ml ^= 1 << 20;
        node[rs].mr ^= 1 << 20;
        swap(node[rs].m0, node[rs].m1);
        node[rs].sum = r - mid - node[rs].sum;
        node[rs].lazy ^= 1;
    } else {
        node[ls].ml = mid - l + 1 | lz << 20;
        node[ls].mr = mid - l + 1 | lz << 20;
        node[ls].m0 = lz ? 0 : mid - l + 1;
        node[ls].m1 = lz ? mid - l + 1 : 0;
        node[ls].sum = lz ? mid - l + 1 : 0;
        node[ls].lazy = lz;
        node[rs].ml = r - mid | lz << 20;
        node[rs].mr = r - mid | lz << 20;
        node[rs].m0 = lz ? 0 : r - mid;
        node[rs].m1 = lz ? r - mid : 0;
        node[rs].sum = lz ? r - mid : 0;
        node[rs].lazy = lz;
    }
}

void segment_build(int i, int l, int r) {
    if (l == r) {
        int v = read_int();
        node[i].ml = 1 | v << 20;
        node[i].mr = 1 | v << 20;
        node[i].m0 = !v;
        node[i].m1 = v;
        node[i].sum = v;
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i, l, r);
    }
    node[i].lazy = 3;
}

void segment_paint(int i, int l, int r, int pl, int pr, int pc) {
    if (pl <= l && r <= pr) {
        if (pc == 2) {
            node[i].ml ^= 1 << 20;
            node[i].mr ^= 1 << 20;
            swap(node[i].m0, node[i].m1);
            node[i].sum = r - l + 1 - node[i].sum;
            node[i].lazy ^= 1;
        } else {
            node[i].ml = r - l + 1 | pc << 20;
            node[i].mr = r - l + 1 | pc << 20;
            node[i].m0 = pc ? 0 : r - l + 1;
            node[i].m1 = pc ? r - l + 1 : 0;
            node[i].sum = pc ? r - l + 1 : 0;
            node[i].lazy = pc; 
        }
        return;
    }
    if (node[i].lazy != 3) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    if (pl <= mid) {
        segment_paint(i << 1, l, mid, pl, pr, pc);
    }
    if (mid + 1 <= pr) {
        segment_paint(i << 1 | 1, mid + 1, r, pl, pr, pc);
    }
    segment_update(i, l, r);
}

int segment_query_sum(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].sum;
    }
    if (node[i].lazy != 3) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1, res = 0;
    if (ql <= mid) {
        res += segment_query_sum(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        res += segment_query_sum(i << 1 | 1, mid + 1, r, ql, qr);
    }
    return res;
}

int segment_query_len(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return node[i].m1;
    }
    if (node[i].lazy != 3) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1, res = 0;
    if (ql <= mid) {
        res = max(res, segment_query_len(i << 1, l, mid, ql, qr));
    }
    if (mid + 1 <= qr) {
        res = max(res, segment_query_len(i << 1 | 1, mid + 1, r, ql, qr));
    }
    if (ql <= mid && mid + 1 <= qr && node[i << 1].mr >> 20 && node[i << 1 | 1].ml >> 20) {
        res = max(res, min(mid - ql + 1, node[i << 1].mr & 0xfffff) + min(qr - mid, node[i << 1 | 1].ml & 0xfffff));
    }
    return res;
}

int main() {
    N = read_int();
    M = read_int();
    segment_build(1, 1, N);
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int l = read_int() + 1;
        int r = read_int() + 1;
        int res = 0;
        if (op <= 2) {
            segment_paint(1, 1, N, l, r, op);
        } else if (op == 3) {
            res = segment_query_sum(1, 1, N, l, r);
            printf("%d\n", res);
        } else if (op == 4) {
            res = segment_query_len(1, 1, N, l, r);
            printf("%d\n", res);
        }
    }
    return 0;
}