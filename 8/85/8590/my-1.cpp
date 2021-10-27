#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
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

int N, T;
char s[MAX_N];
int f[MAX_N];

int main() {
    N = read_string(s + 1);
    for (int i = 2, j = f[0] = 0; i <= N; i ++) {
        for (; j && s[i] != s[j + 1]; j = f[j]);
        f[i] = j += s[i] == s[j + 1];
    }
    T = N - f[N], T = N % T ? N : T;
    write_int(T), write_char('\n');
    for (int i = 0; i < T; i ++) {
        write_int(N / T);
        for (int j = i; j < N; j += T) {
            write_char(' '), write_int(j);
        }
        write_char('\n');
    }
    write_flush();
    return 0;
}