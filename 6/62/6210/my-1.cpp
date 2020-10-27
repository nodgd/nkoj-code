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

const int MAX_N = 2000 + 5;

int N, M;
char a[MAX_N][MAX_N], b[MAX_N][MAX_N];
int f[MAX_N][MAX_N], ans;
int gu[MAX_N], gl[MAX_N], gr[MAX_N];

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = read_int();
        }
    }
    for (int i = 2; i <= N; i ++) {
        char *a0 = a[i], *a1 = a[i - 1];
        for (int j = 2; j <= M; j ++) {
            if (b[i][j] = (a0[j] ^ a0[j - 1]) & (a1[j] ^ a1[j - 1]) & (a0[j] ^ a1[j])) {
                f[i][j] = min(min(f[i - 1][j], f[i][j - 1]), f[i - 1][j - 1]) + 1;
                ans = max(ans, f[i][j]);
            }
        }
    }
    printf("%d\n", (ans + 1) * (ans + 1));
    ans = 1;
    for (int i = 2; i <= N; i ++) {
        for (int j = 2, k; j <= M; j ++) {
            gu[j] = b[i][j] ? gu[j] + 1 : 0;
            for (k = j - 1; k >= 2 && gu[k] >= gu[j]; k = gl[k]);
            gl[j] = k;
        }
        for (int j = M, k; j >= 2; j --) {
            for (k = j + 1; k <= M && gu[k] >= gu[j]; k = gr[k]);
            gr[j] = k;
            if (gu[j]) {
                ans = max(ans, (gu[j] + 1) * (gr[j] - gl[j]));
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}