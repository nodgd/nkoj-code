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
    for (; *s; s ++) {
        write_char(*s);
    }
}

const int MAX_N = 500000 + 5;
typedef long long i64;

int N, Q;
char s[MAX_N];
int f[MAX_N][30], g[MAX_N][22];

int main() {
    N = read_string(s + 1);
    for (int i = N; i >= 1; i --) {
        int c = s[i] - 'a';
        f[i][c] = i + 1;
        for (int j = c; j < 26 && f[i][c]; j ++) {
            f[i][j + 1] = f[f[i][j]][j];
        }
        if (g[i][0] = f[i][26]) {
            for (int j = 0; j < 20 && g[i][j]; j ++) {
                g[i][j + 1] = g[g[i][j]][j];
            }
            for (int j = 0; j < 26; j ++) {
                if (!f[i][j]) {
                    f[i][j] = f[g[i][0]][j];
                }
            }
        }
    }
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int l = read_int(), r = read_int() + 1;
        for (int j = 20; j >= 0; j --) {
            if (g[l][j] && g[l][j] <= r) {
                l = g[l][j];
            }
        }
        write_string(l == r ? "Yes\n" : "No\n");
    }
    write_flush();
    return 0;
}