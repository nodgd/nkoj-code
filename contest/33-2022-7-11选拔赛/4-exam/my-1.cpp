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

const int MAX_N = 200000 + 5;
const int INF32 = 1e9 + 1e7;

int N, Q, LG;
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fa[MAX_N][22], dep[MAX_N], vd[MAX_N];
struct Node {
    int a, b;
    void init(int w[], int n) {
        a = 0, b = INF32;
        for (int i = 0; i < n; i ++) {
            a = sqrt(max(a + w[i], 0));
            b = sqrt(max(b + w[i], 0));
        }
        if (a == b) {
            a = 0;
        } else {
            a = b;
            for (int i = n - 1; i >= 0; i --) {
                a = a * a - w[i];
            }
        }
    }
    inline int calc(int x) {
        return b - (x < a);
    }
    Node operator + (const Node &p) const {
        Node q;
        q.b = p.b - (b < p.a);
        q.a = b == p.a ? a : 0;
        return q;
    }
} fu[MAX_N][22], fd[MAX_N][22];

void dfs_init(int u, int fa_) {
    fa[u][0] = fa_;
    dep[u] = dep[fa_] + 1;
    if (dep[u] > 8) {
        static int w[20];
        for (int j = 0, v = u; j <= 8; j ++) {
            w[j] = vd[v], v = fa[v][0];
        }
        fu[u][3].init(w, 8);
        reverse(w, w + 9);
        fd[u][3].init(w, 8);
    }
    for (int j = 1; ; j ++) {
        int v = fa[u][j - 1];
        fa[u][j] = fa[v][j - 1];
        if (j >= 4) {
            fu[u][j] = fu[u][j - 1] + fu[v][j - 1];
            fd[u][j] = fd[v][j - 1] + fd[u][j - 1];
        }
        if (!fa[u][j]) break;
        LG = max(LG, j);
    }
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa_) {
            dfs_init(ey[j], u);
        }
    }
}
int get_lca(int x, int y) {
    if (dep[x] < dep[y]) swap(x, y);
    for (int j = LG, d = dep[x] - dep[y]; j >= 0; j --) {
        if (d & 1 << j) x = fa[x][j];
    }
    if (x == y) return x;
    for (int j = LG; j >= 0; j --) {
        if (fa[x][j] != fa[y][j]) {
            x = fa[x][j];
            y = fa[y][j];
        }
    }
    return fa[x][0];
}
int go_down(int y, int d, int j, int s) {
    if (j >= 3) {
        if (d & 1 << j) {
            s = go_down(fa[y][j], d ^ 1 << j, j - 1, s);
            s = fd[y][j].calc(s);
        } else {
            s = go_down(y, d, j - 1, s);
        }
    } else if (d > 0) {
        int fy = fa[y][0];
        if (d > 1) s = go_down(fy, d - 1, j, s);
        s = sqrt(max(s + vd[fy], 0));
    }
    return s;
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        vd[i] = read_int();
    }
    dfs_init(1, 0);
    for (int i = 1; i <= Q; i ++) {
        int x = read_int(), y = read_int(), s = read_int();
        int z = get_lca(x, y);
        // fprintf(stderr, "x=%d, y=%d, z=%d\n", x, y, z);
        for (int j = LG, d = dep[x] - dep[z]; j >= 3; j --) {
            if (d & 1 << j) {
                s = fu[x][j].calc(s);
                x = fa[x][j];
            }
        }
        for (; x != z; x = fa[x][0]) {
            s = sqrt(max(s + vd[x], 0));
        }
        s = go_down(y, dep[y] - dep[z], LG, s);
        s = max(s + vd[y], 0);
        printf("%d\n", s);
    }
    return 0;
}