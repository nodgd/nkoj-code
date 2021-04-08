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

const int MAX_N = 50000 + 5;
const int MAX_M = 200000 + 5;
const int MAX_K = 1000000 + 5;

int N, M, K;
int ey[MAX_M], enext[MAX_M], elast[MAX_N];
int dfn[MAX_N], low[MAX_N], dfn_, s[MAX_N], s_top;
struct Operation {
    int ty, x, y, z;
    void write() {
        write_char("jrc"[ty]), write_char(' ');
        write_int(x), write_char(' ');
        write_int(y), write_char("\n  "[ty]);
        if (ty) write_int(z), write_char('\n');
    }
} ans[MAX_K];

inline void op_j(int x, int y) {
    ans[++ K] = (Operation) {0, x, y, 0};
}
inline void op_r(int x, int a, int b) {
    ans[++ K] = (Operation) {1, x, a, b};
}
inline void op_c(int x, int a, int b) {
    ans[++ K] = (Operation) {2, x, a, b};
}
void dfs_tarjan(int u, int fa) {
    dfn[u] = low[u] = ++ dfn_;
    s[++ s_top] = u;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            if (!dfn[v]) {
                dfs_tarjan(v, u);
                low[u] = min(low[u], low[v]);
            } else {
                low[u] = min(low[u], dfn[v]);
            }
        }
    }
    if (!fa) {
        s_top --;
    } else if (low[u] >= dfn[fa]) {
        int t = s[s_top --], v = t;
        op_r(t, 1, 2);
        for (int i = 0; v != u; i ++, t = v) {
            v = s[s_top --];
            op_j(v, t);
            op_c(v, 1, 2);
            op_r(v, 2, i ? 4 : 3);
            op_r(v, 1, 2);
        }
        op_r(u, 2, 3);
        op_j(fa, u);
        op_c(fa, 1, 3);
        op_r(fa, 3, 4);
    }
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1, j = 1; i <= M; i ++) {
        int m = read_int(), x = read_int(), y;
        for (; -- m; x = y) {
            y = read_int();
            ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
            ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (!dfn[i]) dfs_tarjan(i, 0);
    }
    write_int(K), write_char('\n');
    for (int i = 1; i <= K; i ++) {
        ans[i].write();
    }
    write_flush();
    return 0;
}