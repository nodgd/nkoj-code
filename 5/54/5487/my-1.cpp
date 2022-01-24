#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;
const int MAX_SEG = 1 << 22 | 5;;

int R, C, N;
int a[MAX_N], ar[MAX_N], ac[MAX_N];
struct Node {
    int mi, mc, lz;
    inline void modify(int v) {
        mi += v, lz += v;
    }
} node[MAX_SEG];

#define mid (l + r >> 1)
void segment_update(int i) {
    Node &a = node[i], &b = node[i << 1], &c = node[i << 1 | 1];
    int t = min(b.mi, c.mi);
    a.mc = (t == b.mi ? b.mc : 0) + (t == c.mi ? c.mc : 0);
    a.mi = t + a.lz;
}
void segment_build(int i, int l, int r) {
    node[i].mc = r - l + 1;
    if (l == r) return;
    segment_build(i << 1, l, mid);
    segment_build(i << 1 | 1, mid + 1, r);
}
void segment_modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) return node[i].modify(mv);
    if (ml <= mid) segment_modify(i << 1, l, mid, ml, mr, mv);
    if (mid < mr) segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    segment_update(i);
}
#undef mid

inline int get(int r, int c) {
    return r < 0 || r >= R || c < 0 || c >= C ? N : a[r * C + c];
}
void modify_2x2(int r, int c, int v) {
    int t[4] = { get(r - 1, c - 1), get(r - 1, c), get(r, c - 1), get(r, c) };
    sort(t, t + 4);
    if (t[0] < t[1]) segment_modify(1, 0, N - 1, t[0], t[1] - 1, v);
    if (t[2] < t[3]) segment_modify(1, 0, N - 1, t[2], t[3] - 1, v);
}
void give_initial_chart(int R_, int C_, vector<int> r, vector<int> c) {
    R = R_, C = C_, N = R * C;
    for (int i = 0; i < N; i ++) {
        ar[i] = r[i], ac[i] = c[i];
        a[ar[i] * C + ac[i]] = i;
    }
    segment_build(1, 0, N - 1);
    for (int r = 0; r <= R; r ++) {
        for (int c = 0; c <= C; c ++) {
            modify_2x2(r, c, 1);
        }
    }
}
int swap_seats(int x, int y) {
    modify_2x2(ar[x] + 0, ac[x] + 0, -1);
    modify_2x2(ar[x] + 0, ac[x] + 1, -1);
    modify_2x2(ar[x] + 1, ac[x] + 0, -1);
    modify_2x2(ar[x] + 1, ac[x] + 1, -1);
    modify_2x2(ar[y] + 0, ac[y] + 0, -1);
    modify_2x2(ar[y] + 0, ac[y] + 1, -1);
    modify_2x2(ar[y] + 1, ac[y] + 0, -1);
    modify_2x2(ar[y] + 1, ac[y] + 1, -1);
    swap(a[ar[x] * C + ac[x]], a[ar[y] * C + ac[y]]);
    swap(ar[x], ar[y]), swap(ac[x], ac[y]);
    modify_2x2(ar[x] + 0, ac[x] + 0, 1);
    modify_2x2(ar[x] + 0, ac[x] + 1, 1);
    modify_2x2(ar[x] + 1, ac[x] + 0, 1);
    modify_2x2(ar[x] + 1, ac[x] + 1, 1);
    modify_2x2(ar[y] + 0, ac[y] + 0, 1);
    modify_2x2(ar[y] + 0, ac[y] + 1, 1);
    modify_2x2(ar[y] + 1, ac[y] + 0, 1);
    modify_2x2(ar[y] + 1, ac[y] + 1, 1);
    return node[1].mc * (node[1].mi == 4);
}

////////////////////////////////////////////////////////////////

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

int main() {
    int H = read_int();
    int W = read_int();
    int Q = read_int();
    std::vector<int> R(H * W), C(H * W);
    for (int i = 0; i < H * W; i ++) {
        R[i] = read_int();
        C[i] = read_int();
    }
    std::vector<int> A(Q), B(Q);
    for (int j = 0; j < Q; j ++) {
        A[j] = read_int();
        B[j] = read_int();
    }

    give_initial_chart(H, W, R, C);
    for (int j = 0; j < Q; j ++) {
        int answer = swap_seats(A[j], B[j]);
        printf("%d\n", answer);
    }
    return 0;
}