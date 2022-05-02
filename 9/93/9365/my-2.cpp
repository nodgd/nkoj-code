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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 200000 + 5;
const int MAX_SEG = 1 << 19 | 5;

int T, N;
char s[MAX_N];
int pa[MAX_N], pb[MAX_N], w[MAX_N], p[MAX_N];

struct Node {
    int min, lazy;
    void modify(int mv) {
        min += mv, lazy += mv;
    }
} node[MAX_SEG];

#define mid (l + r >> 1)
void build(int i, int l, int r) {
    if (l == r) return node[i].min = w[l] += w[l - 1], (void)0;
    build(i << 1, l, mid);
    build(i << 1 | 1, mid + 1, r);
    node[i].lazy = 0, node[i].min = min(node[i << 1].min, node[i << 1 | 1].min);
}
void modify(int i, int l, int r, int ml, int mr, int mv) {
    if (ml <= l && r <= mr) return node[i].modify(mv);
    if (ml <= mid) modify(i << 1, l, mid, ml, mr, mv);
    if (mid < mr) modify(i << 1 | 1, mid + 1, r, ml, mr, mv);
    node[i].min = min(node[i << 1].min, node[i << 1 | 1].min) + node[i].lazy;
}
void query(int i, int l, int r, int ql, int qr, int lz, int &res) {
    if (ql <= l && r <= qr) return res = min(res, lz + node[i].min), (void)0;
    if (ql <= mid) query(i << 1, l, mid, ql, qr, lz + node[i].lazy, res);
    if (mid < qr) query(i << 1 | 1, mid + 1, r, ql, qr, lz + node[i].lazy, res);
}
#undef mid

void solve() {
    N = read_int(), read_string(s + 1);
    for (int i = 1; i <= N; i ++) {
        int &a = pa[i] = read_int(), &b = pb[i] = read_int(), c = s[a] == '(' ? a : b;
        w[c] = s[c] == '(' ? 1 : -1, w[a ^ b ^ c] = 0, p[a] = b, p[b] = a;
    }
    if (N & 1) return (void)printf("-1\n");
    build(1, 1, N << 1);
    if (node[1].min < 0) return (void)printf("-1\n");
    int K = w[N << 1];
    for (int i = N << 1; i >= 1; i --) w[i] -= w[i - 1];
    for (int i = N << 1; i >= 1 && K; i --) {
        int j = p[i], x = min(i, j), y = max(i, j), t1 = 1e9, t2 = 1e9;
        if (s[i] == s[j] || w[i] + w[j] != 1) continue;
        query(1, 1, N << 1, x, y - 1, 0, t1);
        query(1, 1, N << 1, y, N << 1, 0, t2);
        if (t1 < 1 || t2 < 2) continue;
        modify(1, 1, N << 1, i, N << 1, -1);
        modify(1, 1, N << 1, j, N << 1, -1);
        K -= 2, w[i] --, w[j] --;
    }
    if (K) return (void)printf("-1\n");
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", w[pa[i]] ? 0 : 1, i < N ? ' ' : '\n');
    }
}

int main() {
    for (T = read_int(); T --; solve());
    return 0;
}