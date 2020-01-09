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
inline void write_int(int x) {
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

typedef unsigned int u32;

const int MAX_N = 50000 + 5;
const int MAX_SEG_1 = 1 << 17 | 5;
const int MAX_SEG_2 = 30000000 + 5;

int N, M, total_node;
int root[MAX_SEG_1];

struct SegmentNode {
    u32 cnt, lazy;
    int son[2];
};
SegmentNode node[MAX_SEG_2];

void segment_2_insert(int &i, int l, int r, int a, int b) {
    i = i ? i : ++ total_node;
    if (a <= l && r <= b) {
        node[i].cnt += r - l + 1;
        node[i].lazy ++;
        return;
    }
    int mid = l + r >> 1;
    if (a <= mid) {
        segment_2_insert(node[i].son[0], l, mid, a, b);
    }
    if (mid + 1 <= b) {
        segment_2_insert(node[i].son[1], mid + 1, r, a, b);
    }
    node[i].cnt = node[node[i].son[0]].cnt 
                + node[node[i].son[1]].cnt
                + node[i].lazy * (r - l + 1);
}

void segment_1_insert(int i, int l, int r, int c, int a, int b) {
    segment_2_insert(root[i], 1, N, a, b);
    if (l == r) {
        return;
    }
    int mid = l + r >> 1;
    if (c <= mid) {
        segment_1_insert(i << 1, l, mid, c, a, b);
    } else {
        segment_1_insert(i << 1 | 1, mid + 1, r, c, a, b);
    }
}

u32 segment_2_query(int i, int l, int r, int a, int b) {
    if (!i || a <= l && r <= b) {
        return node[i].cnt;
    }
    int mid = l + r >> 1, res = 0;
    if (a <= mid) {
        res += segment_2_query(node[i].son[0], l, mid, a, b);
    }
    if (mid + 1 <= b) {
        res += segment_2_query(node[i].son[1], mid + 1, r, a, b);
    }
    res += node[i].lazy * (min(r, b) - max(l, a) + 1);
    return res;
}

int segment_1_query(int i, int l, int r, int c, int a, int b) {
    if (l == r) {
        return l;
    }
    int mid = l + r >> 1;
    u32 r_cnt = segment_2_query(root[i << 1 | 1], 1, N, a, b);
    if (c > r_cnt) {
        return segment_1_query(i << 1, l, mid, c - r_cnt, a, b);
    } else {
        return segment_1_query(i << 1 | 1, mid + 1, r, c, a, b);
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int a = read_int();
        int b = read_int();
        int c = read_int();
        if (op == 1) {
            segment_1_insert(1, 1, N, c, a, b);
        } else {
            int res = segment_1_query(1, 1, N, c, a, b);
            write_int(res);
            write_char('\n');
        }
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}