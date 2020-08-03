#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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

const int MAX_N = 200000 + 5;
const int MAX_K = 500000 + 5;

int A, B, K;
int a[MAX_N], ai[MAX_N], b[MAX_N], bi[MAX_N];

void quick_sort(int l, int r, int xi[], int x[]) {
    int i = l, j = r, m = xi[l + r >> 1], t;
    while (i <= j) {
        for (; x[xi[i]] > x[m] || x[xi[i]] == x[m] && xi[i] < m; i ++);
        for (; x[xi[j]] < x[m] || x[xi[j]] == x[m] && xi[j] > m; j --);
        if (i <= j) {
            t = xi[i], xi[i] = xi[j], xi[j] = t;
            i ++, j --;
        }
    }
    if (l < j) {
        quick_sort(l, j, xi, x);
    }
    if (i < r) {
        quick_sort(i, r, xi, x);
    }
}

struct Node {
    i64 val;
    int i, j;
    Node() {}
    Node(int i_, int j_) : i(i_), j(j_) {
        val = 1ll * a[ai[i]] * b[bi[j]];
    }
    inline bool operator < (const Node &b) const {
        if (val != b.val) {
            return val < b.val;
        } else if (i != b.i) {
            return ai[i] > ai[b.i];
        } else {
            return bi[j] > bi[b.j];
        }
    }
} node[MAX_K << 1];
int nn, nh, h[MAX_K];

void heap_shift_up(int i) {
    int t = h[i], j = i >> 1;
    while (j >= 1) {
        if (node[h[j]] < node[t]) {
            h[i] = h[j];
            i = j, j = i >> 1;
        } else {
            break;
        }
    }
    h[i] = t;
}
void heap_shift_down(int i) {
    int t = h[i], j = i << 1;
    while (j <= nh) {
        if (j < nh && node[h[j]] < node[h[j + 1]]) {
            j ++;
        }
        if (node[t] < node[h[j]]) {
            h[i] = h[j];
            i = j, j = i << 1;
        } else {
            break;
        }
    }
    h[i] = t;
}

int main() {
    A = read_int();
    B = read_int();
    for (int i = 1; i <= A; i ++) {
        a[i] = read_int();
        ai[i] = i;
    }
    quick_sort(1, A, ai, a);
    for (int i = 1; i <= B; i ++) {
        b[i] = read_int();
        bi[i] = i;
    }
    quick_sort(1, B, bi, b);
    K = read_int();
    node[nn = 1] = Node(1, 1);
    h[nh = 1] = 1;
    while (K --) {
        int k = h[1], i = node[k].i, j = node[k].j;
        write_i64(node[k].val), write_char(' ');
        write_i64(ai[i]), write_char(' ');
        write_i64(bi[j]), write_char('\n');
        if (j == 1 && i < A) {
            node[k] = Node(i + 1, j);
        } else {
            h[1] = h[nh --];
        }
        heap_shift_down(1);
        if (j < B)  {
            node[++ nn] = Node(i, j + 1);
            h[++ nh] = nn;
            heap_shift_up(nh);
        }
    }
    write_flush();
    return 0;
}