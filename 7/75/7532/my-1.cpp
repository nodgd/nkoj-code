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

const int MAX_N = 300000 + 5;
const int MAX_SEG = 1 << 20 | 5;
const int P = 1000000009;
const int SQ5 = 383008016;          // sqrt(5)
const int SQ5INV = 276601605;       // 1 / sqrt(5)
const int RT1 = (1 + SQ5 + P) / 2;  // (1 + sqrt(5)) / 2
const int RT2 = (1 - SQ5 + P) / 2;  // (1 - sqrt(5)) / 2

int N, M;
int rt1[MAX_N], rt2[MAX_N];         // pow(RT, k)
int qn1[MAX_N], qn2[MAX_N];         // pow(RT, 0) + ... + pow(RT, k)
struct SegmentNode {
    int sum, lz1, lz2;
} node[MAX_SEG];

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

#define mid (l + r >> 1)
inline void segment_update(int i) {
    node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
    node[i].sum -= node[i].sum >= P ? P : 0;
}
inline void node_modify(SegmentNode &no, int a1, int a2, int n) {
    no.sum = (no.sum + 1ll * a1 * qn1[n - 1] - 1ll * a2 * qn2[n - 1] + 1ll * P * P) % P;
    no.lz1 += a1, no.lz1 -= no.lz1 >= P ? P : 0;
    no.lz2 += a2, no.lz2 -= no.lz2 >= P ? P : 0;;
}
inline void segment_pushdown(int i, int l, int r) {
    int lz1 = node[i].lz1, lz2 = node[i].lz2;
    node[i].lz1 = 0, node[i].lz2 = 0;
    node_modify(node[i << 1], lz1, lz2, mid - l + 1);
    lz1 = 1ll * lz1 * rt1[mid - l + 1] % P;
    lz2 = 1ll * lz2 * rt2[mid - l + 1] % P;
    node_modify(node[i << 1 | 1], lz1, lz2, r - mid);
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        int x = read_int();
        node[i].sum = 1ll * x * SQ5 % P;
    } else {
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
void segment_modify(int i, int l, int r, int ml, int mr) {
    if (ml <= l && r <= mr) {
        node_modify(node[i], rt1[l - ml + 1], rt2[l - ml + 1], r - l + 1);
        return;
    }
    if (node[i].lz1) {
        segment_pushdown(i, l, r);
    }
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr);
    }
    if (mid + 1 <= mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr);
    }
    segment_update(i);
}
long long qres;
void segment_query(int i, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        qres += node[i].sum;
        return;
    }
    if (node[i].lz1) {
        segment_pushdown(i, l, r);
    }
    int res = 0;
    if (ql <= mid) {
        segment_query(i << 1, l, mid, ql, qr);
    }
    if (mid + 1 <= qr) {
        segment_query(i << 1 | 1, mid + 1, r, ql, qr);
    }
}
#undef mid

int main() {
    N = read_int();
    M = read_int();
    rt1[0] = rt2[0] = qn1[0] = qn2[0] = 1;
    for (int i = 1; i <= N; i ++) {
        rt1[i] = 1ll * rt1[i - 1] * RT1 % P;
        rt2[i] = 1ll * rt2[i - 1] * RT2 % P;
        qn1[i] = qn1[i - 1] + rt1[i];
        qn1[i] -= qn1[i] >= P ? P : 0;
        qn2[i] = qn2[i - 1] + rt2[i];
        qn2[i] -= qn2[i] >= P ? P : 0;
    }
    segment_build(1, 1, N);
    while (M --) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        if (op == 1) {
            segment_modify(1, 1, N, l, r);
        } else {
            qres = 0, segment_query(1, 1, N, l, r);
            qres = qres * SQ5INV % P;
            printf("%lld\n", qres);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}