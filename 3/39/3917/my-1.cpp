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
const int MAX_SEG = 1 << 18 | 5;
const int P = 1000000007;

struct Pair {
    int x, y;   //x=f[n] y=f[n-1]
};
inline Pair operator + (const Pair &a, const Pair &b) {
    Pair c = (Pair) {a.x + b.x, a.y + b.y};
    c.x -= c.x >= P ? P : 0;
    c.y -= c.y >= P ? P : 0;
    return c;
}
inline Pair operator * (const Pair &a, const Pair &b) {
    Pair c;
    c.x = (1ll * (a.x + a.y) * b.x + 1ll * a.x * b.y) % P;
    c.y = (1ll * a.x * b.x + 1ll * a.y * b.y) % P;
    return c;
}
inline Pair get_fib(int n) {
    Pair a = (Pair) {1, 0};
    Pair c = (Pair) {0, 1};
    while (n) {
        if (n & 1) {
            c = c * a;
        }
        a = a * a;
        n >>= 1;
    }
    return c;
}

int N, M;
Pair qres;
struct SegmentNode {
    Pair sum, lazy;
    inline void modify(const Pair &p) {
        sum = sum * p;
        lazy = lazy * p;
    }
} node[MAX_SEG];
void segment_build(int i, int l, int r) {
    if (l == r) {
        int x = read_int();
        node[i].sum = get_fib(x);
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
        node[i].lazy = (Pair) {0, 1};
    }
}
inline void segment_pushdown(int i) {
    Pair lz = node[i].lazy;
    node[i].lazy = (Pair) {0, 1};
    node[i << 1].modify(lz);
    node[i << 1 | 1].modify(lz);
}
void segment_modify(int i, int l, int r, int ml, int mr, Pair mp) {
    if (ml <= l && r <= mr) {
        node[i].modify(mp);
        return;
    }
    if (node[i].lazy.x) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mp);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mp);
    }
    node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
}
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qres = qres + node[i].sum;
        return;
    }
    if (node[i].lazy.x) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
}

int main() {
    N = read_int();
    M = read_int();
    segment_build(1, 1, N);
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        if (op == 1) {
            int x = read_int();
            Pair xp = get_fib(x);
            segment_modify(1, 1, N, l, r, xp);
        } else {
            qres.x = qres.y = 0;
            segment_query(1, 1, N, l, r);
            printf("%d\n", qres.x);
        }
    }
    return 0;
}