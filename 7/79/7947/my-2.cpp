#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 32 << 20;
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

const int MAX_N = 1000000 + 5;

int N, C, n;
int p[MAX_N], d[MAX_N], elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];

void dfs(int u, int fa) {
    if (d[u]) p[++ n] = u;
    for (int j = elast[u], v; j; j = e[j].next) {
        if ((v = e[j].y) != fa) {
            dfs(v, u);
            d[u] += d[v];
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int(), y = read_int();
        d[x] ++, d[y] ++;
        e[j].y = y, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].next = elast[y], elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        C += d[i] = d[i] == 1;
    }
    dfs(1, 0);
    int K = C + 1 >> 1;
    write_int(K), write_char('\n');
    for (int i = 1; i <= C >> 1; i ++) {
        write_int(p[i]), write_char(' ');
        write_int(p[i + K]), write_char('\n');
    }
    if (C & 1) {
        write_int(p[K]), write_char(' ');
        write_int(p[1]), write_char('\n');
    }
    write_flush();
    return 0;
}