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

typedef unsigned int u32;
typedef unsigned long long u64;

const int MAX_SEG = 10000000 + 5;

int N, M;

struct SegmentNode {
    u64 sum, lza;
    u32 lzd, lzc;
    int son[2];
};

SegmentNode node[MAX_SEG];
int root, total_node;

inline u64 get_sum(u64 a, u64 d, u64 len) {
    return a * len + d * (len * (len - 1) >> 1);
}

void segment_pushdown(int i, int l, int r) {
    int mid = l + r >> 1;
    int ls = node[i].son[0];
    int rs = node[i].son[1];
    if (!ls) {
        node[i].son[0] = ls = ++ total_node;
    }
    if (!rs) {
        node[i].son[1] = rs = ++ total_node;
    }
    if (node[i].lzc) {
        node[i].lzc = 0;
        node[ls].sum = 0;
        node[ls].lza = 0;
        node[ls].lzd = 0;
        node[ls].lzc = 1;
        node[rs].sum = 0;
        node[rs].lza = 0;
        node[rs].lzd = 0;
        node[rs].lzc = 1;
    }
    if (node[i].lza || node[i].lzd) {
        u64 a = node[i].lza;
        u64 d = node[i].lzd;
        node[i].lza = 0;
        node[i].lzd = 0;
        node[ls].sum += get_sum(a, d, mid - l + 1);
        node[ls].lza += a;
        node[ls].lzd += d;
        a += d * (mid - l + 1);
        node[rs].sum += get_sum(a, d, r - mid);
        node[rs].lza += a;
        node[rs].lzd += d;
    }
}

void segment_add(int &i, int l, int r, int al, int ar, u64 aa, u64 ad) {
    i = i ? i : ++ total_node;
    if (al <= l && r <= ar) {
        u64 len = r - l + 1;
        aa += ad * (l - al);
        node[i].sum += get_sum(aa , ad, r - l + 1);
        node[i].lza += aa;
        node[i].lzd += ad;
        return;
    }
    if (node[i].lzc || node[i].lza || node[i].lzd) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    if (al <= mid) {
        segment_add(node[i].son[0], l, mid, al, ar, aa, ad);
    }
    if (mid + 1 <= ar) {
        segment_add(node[i].son[1], mid + 1, r, al, ar, aa, ad);
    }
    node[i].sum = node[node[i].son[0]].sum + node[node[i].son[1]].sum;
}

u64 segment_clear(int i, int l, int r, int cl, int cr) {
    if (!node[i].sum || cl <= l && r <= cr) {
        u64 res = node[i].sum;
        node[i].sum = 0;
        node[i].lza = 0;
        node[i].lzd = 0;
        node[i].lzc = 1;
        return res;
    }
    if (node[i].lzc || node[i].lza || node[i].lzd) {
        segment_pushdown(i, l, r);
    }
    int mid = l + r >> 1;
    u64 res = 0;
    if (cl <= mid) {
        res += segment_clear(node[i].son[0], l, mid, cl, cr);
    }
    if (mid + 1 <= cr) {
        res += segment_clear(node[i].son[1], mid + 1, r, cl, cr);
    }
    node[i].sum = node[node[i].son[0]].sum + node[node[i].son[1]].sum;
    return res;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        if (op == 1) {
            segment_add(root, 1, N, l, r, 1, 1);
            u64 len = r - l + 1;
        } else {
            u64 res = segment_clear(root, 1, N, l, r);
            printf("%llu\n", res);
        }
    }
    fprintf(stderr, "clock=%d, total_node=%d\n", clock(), total_node);
    return 0;
}