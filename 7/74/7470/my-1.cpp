#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, rp == rt ? -1 : *rp ++) : *rp ++;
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
inline void write_string(const char *s) {
    while (*s) {
        *wp ++ = *s ++;
        if (wp == wb + BUFFER_SIZE) {
            write_flush();
        }
    }
}

const int MAX_N = 5000005;

char str[MAX_N << 1], ans[MAX_N];
int N, pn, pos[MAX_N], f[MAX_N << 1];

void solve(const char s[], int n) {
    f[0] = -1;
    for (int i = 1, j = -1; i < n; i ++) {
        for (; j >= 0 && s[i] != s[j + 1]; j = f[j]);
        f[i] = j += s[i] == s[j + 1];
    }
    for (int i = n - 1; i >= 0; i = f[i]) {
        for (int j = n - i + 1; j <= n - 1 - f[i] && j <= N; j ++) {
            ans[N - j] = '1';
        }
    }
}

int main() {
    while (N = read_string(str)) {
        for (int i = 0; i < N; i ++) {
            str[i + N] = str[i];
            if (str[i] == str[i + 1]) {
                pos[++ pn] = i + 1;
            }
            ans[i] = '0';
        }
        if (!pn) {
            ans[0] = '1';
            solve(str, N + N);
        } else {
            ans[1] = '0';
            pos[++ pn] = pos[1] + N;
            for (int i = 1; i < pn; i ++) {
                solve(str + pos[i], pos[i + 1] - pos[i]);
            }
        }
        ans[N] = '\n', ans[N + 1] = 0;
        write_string(ans);
        
        for (int i = 0; i <= N + N; str[i ++] = 0);
        pn = 0;
    }
    write_flush();
    return 0;
}