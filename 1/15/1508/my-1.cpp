#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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
inline void write_i64(i64 x) {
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

int N;
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
i64 f[MAX_N][6];

void dp_inside(int u, int fa) {
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            dp_inside(v, u);
            f[u][0] += f[v][0];
            f[u][1] += f[v][1];
            f[u][2] += f[v][2];
        }
    }
    f[u][2] += f[u][1] * 2 + f[u][0];
    f[u][1] += f[u][0];
    f[u][0] += 1;
}
void dp_outside(int u, int fa) {
    for (int j = elast[u]; j; j = enext[j]) {
        int v = ey[j];
        if (v != fa) {
            f[v][3] = N - f[v][0];
            f[v][4] = (f[u][1] + f[u][4]) - (f[v][1] + f[v][0]) + f[v][3];
            f[v][5] = (f[u][2] + f[u][5]) - (f[v][2] + f[v][1] * 2 + f[v][0]) + f[v][4] * 2 - f[v][3];
            dp_outside(v, u);
        }
    }
}

int main() {
    N = read_int();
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
    dp_inside(1, 0);
    dp_outside(1, 0);
    for (int i = 1; i <= N; i ++) {
        write_i64(f[i][2] + f[i][5]);
        write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}