#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
    i64 x = 0;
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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_i64(i64 x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_M = 100000 + 5;
const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;

int N, M;
i64 q[MAX_M][3];
i64 p[MAX_N];

template<typename Ty>
void quick_sort(Ty x[], int l, int r) {
    int i = l, j = r;
    Ty m = x[l + r >> 1], t;
    while (i <= j) {
        for (; x[i] < m; i ++);
        for (; x[j] > m; j --);
        if (i <= j) {
            t = x[i], x[i] = x[j], x[j] = t;
            i ++, j --;
        }
    }
    if (l < j) quick_sort(x, l, j);
    if (i < r) quick_sort(x, i, r);
}
template<typename Ty>
int binary_search(const Ty x[], int l, int r, Ty val) {
    while (l < r) {
        int mid = l + r >> 1;
        if (x[mid] < val) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    return l;
}

struct SegmentNode {
    int left0, left1, lazy;
} node[MAX_SEG];

inline void segment_update(int i) {
    register SegmentNode* a = &node[i];
    register SegmentNode* b = &node[i << 1];
    register SegmentNode* c = &node[i << 1 | 1];
    a->left0 = min(b->left0, c->left0);
    a->left1 = min(b->left1, c->left1);
}
inline void segment_pushdown(int i, int l, int r) {
    register int m1 = l + r + 2 >> 1;
    register SegmentNode* a = &node[i];
    register SegmentNode* b = &node[i << 1];
    register SegmentNode* c = &node[i << 1 | 1];
    if (a->lazy & 1) {
        b->left0 = l,   b->left1 = N,   b->lazy = 1;
        c->left0 = m1,  c->left1 = N,   c->lazy = 1;
    } else if (a->lazy & 2) {
        b->left0 = N,   b->left1 = l,   b->lazy = 2;
        c->left0 = N,   c->left1 = m1,  c->lazy = 2;
    } else if (a->lazy & 4) {
        register int t;
        t = b->left0, b->left0 = b->left1, b->left1 = t;
        b->lazy ^= b->lazy & 3 ? 3 : 4;
        t = c->left0, c->left0 = c->left1, c->left1 = t;
        c->lazy ^= c->lazy & 3 ? 3 : 4;
    }
    a->lazy = 0;
}
void segment_build(int i, int l, int r) {
    register SegmentNode* a = &node[i];
    a->left0 = l,   a->left1 = N,   a->lazy = 0;
    if (l < r) {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
    }
}
void segment_modify(int i, int l, int r, int ml, int mr, int mt) {
    if (ml <= l && r <= mr) {
        register SegmentNode* a = &node[i];
        if (mt == 2) {
            a->left0 = l,   a->left1 = N,   a->lazy = 1;
        } else if (mt == 1) {
            a->left0 = N,   a->left1 = l,   a->lazy = 2;
        } else {
            register int t;
            t = a->left0, a->left0 = a->left1, a->left1 = t;
            a->lazy ^= a->lazy & 3 ? 3 : 4;
        }
    } else {
        if (node[i].lazy) {
            segment_pushdown(i, l, r);
        }
        int mid = l + r >> 1;
        if (ml <= mid) {
            segment_modify(i << 1, l, mid, ml, mr, mt);
        }
        if (mid + 1 <= mr) {
            segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mt);
        }
        segment_update(i);
    }
}

int main() {
    M = read_i64();
    p[++ N] = 1;
    for (int i = 1; i <= M; i ++) {
        q[i][0] = read_i64();
        q[i][1] = read_i64();
        q[i][2] = read_i64() + 1;
        p[++ N] = q[i][1];
        p[++ N] = q[i][2];
    }
    quick_sort(p, 1, N);
    int N_ = N;
    for (int i = N = 1; i <= N_; i ++) {
        if (p[i] != p[N]) {
            p[++ N] = p[i];
        }
    }
    segment_build(1, 1, N);
    for (int i = 1; i <= M; i ++) {
        int op = q[i][0];
        int l = binary_search(p, 1, N, q[i][1]);
        int r = binary_search(p, 1, N, q[i][2]) - 1;
        segment_modify(1, 1, N, l, r, op);
        write_i64(p[node[1].left0]), write_char('\n');
    }
    write_flush();
    return 0;
}