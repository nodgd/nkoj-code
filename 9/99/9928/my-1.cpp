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
inline void write_string(const char* s) {
    for (; *s; s ++) write_char(*s);
}

const int MAX_N = 1000000 + 5;

int N, M, Q;
int col[MAX_N], odd[MAX_N], elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];

void dfs(int u, int c) {
    col[u] = c;
    for (int j = elast[u], v; j; j = e[j].next) {
        if (!col[v = e[j].y]) {
            dfs(v, -c);
        } else if (col[v] == c) {
            odd[abs(c)] = 1;
        }
    }
}

int main() {
    read_int(), N = read_int(), M = read_int();
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int(), y = read_int();
        e[j].y = y, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].next = elast[y], elast[y] = j ++;
    }
    for (int i = 1, c = 0; i <= N; i ++) {
        if (!col[i]) dfs(i, ++ c);
    }
    for (Q = read_int(); Q --; ) {
        int x = read_int(), y = read_int();
        if (abs(col[x]) != abs(col[y])) {
            write_string("-1\n");
        } else if (x == y) {
            write_string("0\n");
        } else if (odd[abs(col[x])] || col[x] == -col[y]) {
            write_string("1\n");
        } else {
            write_string("2\n");
        }
    }
    write_flush();
    return 0;
}