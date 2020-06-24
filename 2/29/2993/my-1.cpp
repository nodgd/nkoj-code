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

const int MAX_N = 1000000 + 5;
const int P = 1000000007;

int T, N, ans;
char a[MAX_N];
int f[MAX_N], g[MAX_N], h[MAX_N];

int main() {
    T = read_int();
    while (T --) {
        N = read_string(a + 1);
        f[1] = 0;
        h[0] = 0, h[1] = 1;
        for (int i = 2, j = 0; i <= N; i ++) {
            for (; j && a[i] != a[j + 1]; j = f[j]);
            j += a[i] == a[j + 1];
            f[i] = g[i] = j;
            h[i] = h[j] + 1;
        }
        ans = 1;
        for (int i = N; i >= 2; i --) {
            int j = g[i];
            for (; j << 1 > i; j = f[j]);
            g[f[i]] = g[f[i]] > j ? j : g[f[i]];
            ans = 1ll * ans * (h[j] + 1) % P;
        }
        printf("%d\n", ans);
    }
    return 0;
}