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

const int MAX_N = 500000 + 5;
const int MAX_SEG = 1 << 20 | 5;

int N, M;
struct SegmentNode {
    int sum, lz;
} node[MAX_SEG];
map<int,int> sb;

#define mid (l + r >> 1)
void segment_update(int i) {
    node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum;
}
void segment_pushdown(int i, int l, int r) {
    int &lz = node[i].lz;
    if (lz) {
        node[i << 1].sum = lz * (mid - l + 1);
        node[i << 1].lz = lz;
        node[i << 1 | 1].sum = lz * (r - mid);
        node[i << 1 | 1].lz = lz;
        lz = 0;
    }
}
void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].sum = mv * (r - l + 1);
        node[i].lz = mv;
        return;
    }
    segment_pushdown(i, l, r);
    if (ml <= mid) {
        segment_modify(i << 1, l, mid, ml, mr, mv);
    }
    if (mid < mr) {
        segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i);
}
int segment_query(int i, int l, int r, int qr) {
    if (r <= qr) {
        return node[i].sum;
    }
    if (node[i].lz) {
        return node[i].lz * (min(r, qr) - l + 1);
    }
    int res = segment_query(i << 1, l, mid, qr);
    if (mid < qr) {
        res += segment_query(i << 1 | 1, mid + 1, r, qr);
    }
    return res;
}
void segment_build(int i, int l, int r) {
    if (l == r) {
        node[i].sum = read_int();
    } else {
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}
#undef mid

void b_split(int p) {
    if (p == 1 || p == N + 1) return;
    auto i = sb.lower_bound(p);
    auto j = i;
    if (i == sb.begin() || (-- j)->first < p - 1) {
        sb[p - 1] = i->second;
    }
}
void b_cover(int l, int r, int x) {
    b_split(l), b_split(r + 1);
    auto i = sb.lower_bound(l);
    for (; i != sb.end() && i->first <= r; i = sb.erase(i));
    sb[r] = x;
}
int b_query(int l, int r) {
    int res = 0;
    for (auto i = sb.lower_bound(l); ; i ++) {
        int len = min(i->first, r) - l + 1;
        int sum = segment_query(1, 1, N, i->second);
        res += sum * len;
        l = i->first + 1;
        if (l > r) break;
    }
    return res;
}

int main() {
    N = read_int(), M = read_int();
    segment_build(1, 1, N);
    for (int i = 1, t = 0; i <= N; i ++) {
        int b = read_int();
        if (b != t && t) sb[i - 1] = t;
        t = b;
        if (i == N) sb[N] = b;
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int(), l = read_int(), r = read_int();
        int x = op < 3 ? read_int() : 0;
        if (op == 1) {
            segment_modify(1, 1, N, l, r, x);
        } else if (op == 2) {
            b_cover(l, r, x);
        } else {
            printf("%u\n", b_query(l, r));
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}