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
const int K = 31;

int N, M, Q, J;
int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int xsum[MAX_N], a[MAX_N], lg2[MAX_N];
int ql[MAX_N], qr[MAX_N], qz[MAX_N];
vector<int> qlist[20];
struct Node {
    int n, b[K];
    inline int query(register int x) {
        for (register int i = 0; i < n; i ++) {
            x = min(x, x ^ b[i]);
        }
        return x;
    }
    inline void push(register int x) {
        for (register int i = 0; i < n; i ++) {
            x = min(x, x ^ b[i]);
        }
        if (x) {
            b[n ++] = x;
        }
    }
    inline void push(const Node &p) {
        for (int i = 0; i < p.n; i ++) {
            push(p.b[i]);
        }
    }
} f[MAX_SEG], res;

void dfs_xsum(int u, int fa) {
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            xsum[v] = xsum[u] ^ ez[j];
            dfs_xsum(v, u);
        }
    }
}
int main() {
    N = read_int();
    M = read_int();
    Q = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    dfs_xsum(1, 0);
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        a[i] = z ^ xsum[x] ^ xsum[y];
    }
    for (int i = 2; i <= N; i ++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    for (int i = 1; i <= Q; i ++) {
        int x = read_int();
        int y = read_int();
        ql[i] = read_int();
        qr[i] = read_int();
        qz[i] = xsum[x] ^ xsum[y];
        int j = lg2[qr[i] - ql[i] + 1];
        qlist[j].push_back(i);
        J = J < j ? j : J;
    }
    for (int i = 1; i <= N; i ++) {
        f[i].push(a[i]);
    }
    fprintf(stderr, "J=%d\n", J);
    for (int j = 0; j <= J; j ++) {
        if (j == 0) {
            for (int i = 1; i <= N; i ++) {
                f[i].push(a[i]);
            }
        } else {
            for (int i = 1; i + (1 << j) - 1 <= N; i ++) {
                f[i].push(f[i + (1 << j - 1)]);
            }
        }
        fprintf(stderr, "j=%d, clock=%d\n", j, clock());
        for (int i: qlist[j]) {
            res = f[ql[i]];
            res.push(f[qr[i] - (1 << j) + 1]);
            qz[i] = res.query(qz[i]);
        }
        fprintf(stderr, "j=%d, clock=%d\n", j, clock());
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qz[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}