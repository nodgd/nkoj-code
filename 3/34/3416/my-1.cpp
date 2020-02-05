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

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;

int N, Q;
char s0[MAX_N];
struct SegmentNode {
    int cnt : 24;
    int lazy : 8;
};
struct SegmentTree {
    SegmentNode node[MAX_SEG];
    inline void segment_update(int i) {
        node[i].cnt = node[i << 1].cnt + node[i << 1 | 1].cnt;
    }
    inline void segment_pushdown(int i, int l, int r) {
        int lz = node[i].lazy - 1;
        int mid = l + r >> 1;
        node[i].lazy = 0;
        node[i << 1].cnt = lz * (mid - l + 1);
        node[i << 1].lazy = lz + 1;
        node[i << 1 | 1].cnt = lz * (r - mid);
        node[i << 1 | 1].lazy = lz + 1;
    }
    void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
        if (ml <= l && r <= mr) {
            node[i].cnt = mv * (r - l + 1);
            node[i].lazy = mv + 1;
            return;
        }
        if (node[i].lazy) {
            segment_pushdown(i, l, r);
        }
        int mid = l + r >> 1;
        if (ml <= mid) {
            segment_modify(i << 1, l, mid, ml, mr, mv);
        }
        if (mid + 1 <= mr) {
            segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
        }
        segment_update(i);
    }
    int segment_query(int i, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) {
            return node[i].cnt;
        }
        if (node[i].lazy) {
            segment_pushdown(i, l, r);
        }
        int mid = l + r >> 1, res = 0;
        if (ql <= mid) {
            res += segment_query(i << 1, l, mid, ql, qr);
        }
        if (mid + 1 <= qr) {
            res += segment_query(i << 1 | 1, mid + 1, r, ql, qr);
        }
        return res;
    }
    void segment_flush(int i, int l, int r, char ch) {
        if (l == r) {
            if (node[i].cnt) {
                s0[l] = ch;
            }
            return;
        }
        if (node[i].cnt == 0 || node[i].lazy == 1) {
            return;
        } else if (node[i].lazy == 2) {
            for (int j = l; j <= r; j ++) {
                s0[j] = ch;
            }
            return;
        }
        int mid = l + r >> 1;
        segment_flush(i << 1, l, mid, ch);
        segment_flush(i << 1 | 1, mid + 1, r, ch);
    }
};
SegmentTree tr[26];

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        char ch = read_char();
        while (ch < 'a') {
            ch = read_char();
        }
        tr[ch - 'a'].segment_modify(1, 1, N, i, i, 1);
    }
    while (Q --) {
        int l = read_int();
        int r = read_int();
        int k = read_int() ? 1 : -1;
        static int cnt[26];
        for (int ch = 0; ch < 26; ch ++) {
            cnt[ch] = tr[ch].segment_query(1, 1, N, l, r);
        }
        for (int ch = k == 1 ? 0 : 25, p = l; ch < 26 && ch >= 0; ch += k) {
            if (cnt[ch]) {
                tr[ch].segment_modify(1, 1, N, l, r, 0);
                tr[ch].segment_modify(1, 1, N, p, p + cnt[ch] - 1, 1);
                p += cnt[ch];
            }
        }
    }
    for (int ch = 0; ch < 26; ch ++) {
        tr[ch].segment_flush(1, 1, N, ch + 'a');
    }
    s0[N + 1] = 0;
    printf("%s\n", s0 + 1);
    return 0;
}