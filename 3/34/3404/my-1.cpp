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

const int MAX_N = 1000000000 + 5;
const int MAX_Q = 200000 + 5;
const int MAX_SEG = 10000000 + 5;

int N, Q;
set<int> ate;

struct SegmentNode {
    int son[2], lazy;
};
int root_row, root_col, total_node;
SegmentNode node[MAX_SEG];

void segment_modify(int &i, int l, int r, int ml, int mr, int mv) {
    i = i ? i : ++ total_node;
    if (ml <= l && r <= mr) {
        node[i].lazy = max(node[i].lazy, mv);
        return;
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_modify(node[i].son[0], l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_modify(node[i].son[1], mid + 1, r, ml, mr, mv);
    }
}

int segment_query(int i, int l, int r, int pos) {
    if (!i || l == r) {
        return node[i].lazy;
    }
    int mid = l + r >> 1, res = 0;
    if (pos <= mid) {
        res = segment_query(node[i].son[0], l, mid, pos);
    }
    if (mid + 1 <= pos) {
        res = segment_query(node[i].son[1], mid + 1, r, pos);
    }
    return max(res, node[i].lazy);
}

int main() {
    N = read_int();
    Q = read_int();
    while (Q --) {
        int x = read_int();
        int y = read_int();
        char dir = read_char();
        while (dir < 'A') {
            dir = read_char();
        }
        if (ate.count(x)) {
            printf("0\n");
        } else if (dir == 'L') {
            int x0 = segment_query(root_row, 1, N, y);
            printf("%d\n", x - x0);
            segment_modify(root_col, 1, N, x0 + 1, x, y);
        } else {
            int y0 = segment_query(root_col, 1, N, x);
            printf("%d\n", y - y0);
            segment_modify(root_row, 1, N, y0 + 1, y, x);
        }
        ate.insert(x);
    }
    return 0;
}