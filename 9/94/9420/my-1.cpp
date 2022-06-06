#include <bits/stdc++.h>

using namespace std;

typedef __uint128_t u128;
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
inline u128 read_binary() {
    char ch = read_char();
    while (ch < '0' || ch > '1') {
        ch = read_char();
    }
    u128 x = 0;
    for (; ch >= '0'; ch = read_char()) {
        x = x << 1 | (ch - '0');
    }
    return x;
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
inline void write_binary(u128 x) {
    for (int i = 127; i >= 0; i --) {
        write_char('0' + (x >> i & 1));
    }
}

const int MAX_N = 70 + 5;
const int MAX_LEN = 128 + 5;

char task[MAX_LEN];
int T, N;
u128 f[MAX_N + 5];

string to_string(u128 x) {
    static char s[MAX_LEN], i;
    string t;
    if (x == 0) return "0";
    for (i = 0; x; x /= 10) s[i ++] = '0' + x % 10;
    for (; i --; ) t += s[i];
    return t;
}

void init_catalan() {
    N = 70;
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < i; j ++) {
            f[i] += f[j] * f[i - 1 - j];
        }
    }
}

namespace ENCODE {
    int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    int son[MAX_N], bro[MAX_N], siz[MAX_N], deg[MAX_N];
    void dfs1(int u, int fa) {
        for (int j = elast[u], v; j; j = enext[j]) {
            if ((v = ey[j]) != fa) {
                bro[v] = son[u];
                son[u] = v;
                dfs1(v, u);
                siz[v] += siz[bro[v]];
            }
        }
        siz[u] = siz[son[u]] + 1;
    }
    u128 dfs2(int u) {
        if (!u) return 0;
        // printf("dfs2: u=%d\n", u);
        u128 s = 0;
        for (int i = 0; i < siz[son[u]]; i ++) {
            s += f[i] * f[siz[u] - 1 - i];
            // printf("u=%d, s+=f[%d]*f[%d]  s=%s\n", u, i, siz[u] - 1 - i, to_string(s).c_str());
        }
        u128 s1 = dfs2(son[u]);
        u128 s2 = dfs2(bro[u]);
        s += s1 * f[siz[bro[u]]] + s2;
        return s;
    }
    void main() {
        N = read_int();
        // printf("N=%d\n", N);
        if (N == 1) {
            write_binary(0);
            write_char('\n');
        } else {
            for (int i = 1, j = 2; i < N; i ++) {
                int x = read_int(), y = read_int();
                ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
                ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
                deg[x] ++, deg[y] ++;
            }
            int r = 0;
            for (r = 1; r <= N && deg[r] > 1; r ++);
            dfs1(r, 0);
            u128 s = 1;
            for (int i = 0; i <= N - 3; i ++) {
                s += f[i];
            }
            // printf("    r=%d %d    s=%s\n", r, son[son[r]], to_string(s).c_str());
            r = son[son[r]];
            s += dfs2(r);
            // printf("s=%s\n\n", to_string(s).c_str());
            write_binary(s);
            write_char('\n');
        }
        for (int i = 1; i <= N; i ++) {
            son[i] = bro[i] = elast[i] = siz[i] = deg[i] = 0;
        }
    }
}
namespace DECODE {
    int V, E;
    int ex[MAX_N], ey[MAX_N];
    void add_edge(int x, int y) {
        E ++, ex[E] = x, ey[E] = y;
    }
    void dfs(u128 s, int siz, int fa) {
        if (!siz) return;
        int u = ++ V, t;
        add_edge(u, fa);
        for (t = 0; t < siz; t ++) {
            if (s < f[t] * f[siz - 1 - t]) {
                break;
            }
            s -= f[t] * f[siz - 1 - t];
        }
        u128 s1 = s / f[siz - 1 - t];
        u128 s2 = s % f[siz - 1 - t];
        dfs(s1, t, u);
        dfs(s2, siz - 1 - t, fa);
    }
    void main() {
        u128 s = read_binary();
        // printf("s=%s\n", to_string(s).c_str());
        if (s == 0) {
            write_int(1), write_char('\n');
        } else {
            s --;
            for (int i = 0; ; i ++) {
                if (s < f[i]) {
                    N = i + 2;
                    break;
                }
                s -= f[i];
            }
            // printf("N=%d  s=%s\n", N, to_string(s).c_str());
            write_int(N), write_char('\n');
            add_edge(1, 2);
            V = 2;
            dfs(s, N - 2, 2);
            assert(V == N);
            assert(E == N - 1);
            for (int i = 1; i <= E; i ++) {
                write_int(ex[i]), write_char(' ');
                write_int(ey[i]), write_char('\n');
            }
        }
        V = E = 0;
    }
}

int main() {
    init_catalan();
    assert(read_string(task) == 6);
    T = read_int();
    if (strcmp(task, "encode") == 0) {
        for (int i = 1; i <= T; i ++) {
            ENCODE::main();
        }
    } else if (strcmp(task, "decode") == 0) {
        for (int i = 1; i <= T; i ++) {
            DECODE::main();
        }
    } else {
        assert(0);
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}