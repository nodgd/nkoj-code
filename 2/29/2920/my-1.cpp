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

typedef unsigned short u16;

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;
const int P = 2009;

int N, M, ans, a0[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], son_range[MAX_N][2], bfi[MAX_N], bfi_, old_id[MAX_N];

struct SegmentNode {
    u16 sum, lazy;
};
SegmentNode node[MAX_SEG];

void bfs() {
    int *q = (int*)node;
    int q_head = 0, q_tail = 1;
    q[0] = 1;
    bfi[1] = ++ bfi_;
    while (q_head != q_tail) {
        int u = q[q_head ++];
        old_id[bfi[u]] = u;
        son_range[u][0] = bfi_ + 1;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fath[u]) {
                fath[v] = u;
                bfi[v] = ++ bfi_;
                q[q_tail ++] = v;
            }
        }
        son_range[u][1] = bfi_;
    }
}

inline void segment_update(int i) {
    node[i].sum -= (node[i].sum = node[i << 1].sum + node[i << 1 | 1].sum) >= P ? P : 0;
}

inline void segment_pushdown(int i) {
    int lz = node[i].lazy;
    node[i].lazy = 1;
    node[i << 1].sum = node[i << 1].sum * lz % P;
    node[i << 1].lazy = node[i << 1].lazy * lz % P;
    node[i << 1 | 1].sum = node[i << 1 | 1].sum * lz % P;
    node[i << 1 | 1].lazy = node[i << 1 | 1].lazy * lz % P; 
}

void segment_build(int i, int l, int r) {
    node[i].lazy = 1;
    if (l == r) {
        int u = old_id[l];
        node[i].sum = a0[u];
    } else {
        int mid = l + r >> 1;
        segment_build(i << 1, l, mid);
        segment_build(i << 1 | 1, mid + 1, r);
        segment_update(i);
    }
}

void segment_add(int i, int l, int r, int pos) {
    node[i].sum -= ++ node[i].sum >= P ?  P : 0;
    if (l == r) {
        return;
    }
    if (node[i].lazy != 1) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (pos <= mid) {
        segment_add(i << 1, l, mid, pos);
    } else {
        segment_add(i << 1 | 1, mid + 1, r, pos);
    }
}

void segment_multi(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) {
        node[i].sum -= (node[i].sum *= mv) >= P ? P : 0;
        node[i].lazy -= (node[i].lazy *= mv) >= P ? P : 0;
        return;
    }
    if (node[i].lazy != 1) {
        segment_pushdown(i);
    }
    int mid = l + r >> 1;
    if (ml <= mid) {
        segment_multi(i << 1, l, mid, ml, mr, mv);
    }
    if (mid + 1 <= mr) {
        segment_multi(i << 1 | 1, mid + 1, r, ml, mr, mv);
    }
    segment_update(i);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a0[i] = read_int() % P;
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    bfs();
    segment_build(1, 1, N);
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int x = read_int();
        if (op == 1) {
            segment_add(1, 1, N, bfi[x]);
            ans -= ++ ans >= P ? P : 0;
        } else {
            int tmp_sum = node[1].sum;
            segment_multi(1, 1, N, bfi[x], bfi[x], op == 2 ? 2 : 0);
            if (fath[x]) {
                segment_multi(1, 1, N, bfi[fath[x]], bfi[fath[x]], op == 2 ? 2 : 0);
            }
            if (son_range[x][0] <= son_range[x][1]) {
                segment_multi(1, 1, N, son_range[x][0], son_range[x][1], op == 2 ? 2 : 0);
            }
            if (op == 2) {
                ans = (ans + node[1].sum - tmp_sum + P) % P;
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}