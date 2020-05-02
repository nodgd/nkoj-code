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

const int MAX_N = 200000 + 5;

int N, K, a[MAX_N], b[MAX_N];
int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];

void dfs(int u, int fa, int x) {
    a[u] = x;
    for (int j = elast[u]; j; j = enext[j]) {
        if (ey[j] != fa) {
            dfs(ey[j], u, x ^ 1);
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
    dfs(1, 0, -1);
    for (int i = 1; i <= N; i ++) {
        K += a[i] == -1;
    }
    if (K <= N / 3) {
        fprintf(stderr, "K < N / 3\n");
        for (int i = 1, j = 3; i <= N; i ++) {
            if (a[i] == -1) {
                a[i] = j;
                b[j] = 1;
                j += 3;
            }
        }
        for (int i = 1, j = 1; i <= N; i ++) {
            if (a[i] < 0) {
                a[i] = j;
                b[j] = 1;
                for (; b[j]; j ++);
            }
        }
    } else if (N - K <= N / 3) {
        fprintf(stderr, "N - K < N / 3\n");
        for (int i = 1, j = 3; i <= N; i ++) {
            if (a[i] == -2) {
                a[i] = j;
                b[j] = 1;
                j += 3;
            }
        }
        for (int i = 1, j = 1; i <= N; i ++) {
            if (a[i] < 0) {
                a[i] = j;
                b[j] = 1;
                for (; b[j]; j ++);
            }
        }
    } else {
        fprintf(stderr, "else\n");
        for (int i = 1, j = 1, k = 2; i <= N; i ++) {
            if (a[i] == -1 && j <= N) {
                a[i] = j;
                j += 3;
            } else if (a[i] == -2 && k <= N) {
                a[i] = k;
                k += 3;
            }
        }
        for (int i = 1, j = 3; i <= N; i ++) {
            if (a[i] < 0) {
                a[i] = j;
                j += 3;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}