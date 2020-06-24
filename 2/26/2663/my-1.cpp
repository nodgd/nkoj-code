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

const int MAX_N = 1000 + 5;
const int P = 479 << 21 | 1;
const int BX = 151, BY = 515;

int N, M, ans;
int a[MAX_N][MAX_N];
int bx[MAX_N], by[MAX_N];
int h0[MAX_N][MAX_N], h1[MAX_N][MAX_N], h2[MAX_N][MAX_N];

void init_hash() {
    bx[0] = by[0] = 1;
    for (int i = 1; i <= N; i ++) {
        bx[i] = 1ll * bx[i - 1] * BX % P;
    }
    for (int j = 1; j <= M; j ++) {
        by[j] = 1ll * by[j - 1] * BY % P;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            h0[i][j] = ((1ll * h0[i - 1][j] * BX + 1ll * h0[i][j - 1] * BY - 1ll * h0[i - 1][j - 1] * BX * BY + a[i][j]) % P + P) % P;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = M; j >= 1; j --) {
            h1[i][j] = ((1ll * h1[i - 1][j] * BX + 1ll * h1[i][j + 1] * BY - 1ll * h1[i - 1][j + 1] * BX * BY + a[i][j]) % P + P) % P;
        }
    }
    for (int i = N; i >= 1; i --) {
        for (int j = 1; j <= M; j ++) {
            h2[i][j] = ((1ll * h2[i + 1][j] * BX + 1ll * h2[i][j - 1] * BY - 1ll * h2[i + 1][j - 1] * BX * BY + a[i][j]) % P + P) % P;
        }
    }
}
bool check(int x0, int x1, int y0, int y1) {
    int tx = bx[x1 - x0 + 1];
    int ty = by[y1 - y0 + 1];;
    int t0 = ((
        (h0[x1][y1] - 1ll * h0[x0 - 1][y1] * tx) - 
        (h0[x1][y0 - 1] - 1ll * h0[x0 - 1][y0 - 1] * tx) % P * ty
    ) % P + P) % P;
    int t1 = ((
        (h1[x1][y0] - 1ll * h1[x0 - 1][y0] * tx) -
        (h1[x1][y1 + 1] - 1ll * h1[x0 - 1][y1 + 1] * tx) % P * ty
    ) % P + P) % P;
    int t2 = ((
        (h2[x0][y1] - 1ll * h2[x1 + 1][y1] * tx) -
        (h2[x0][y0 - 1] - 1ll * h2[x1 + 1][y0 - 1] * tx) % P * ty
    ) % P + P) % P;
    return t0 == t1 && t0 == t2;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = read_int();
        }
    }
    init_hash();
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= M; y ++) {
            int l = 0, r = min(min(x - 1, N - x), min(y - 1, M - y));
            while (l < r) {
                int mid = l + r + 1 >> 1;
                if (check(x - mid, x + mid, y - mid, y + mid)) {
                    l = mid;
                } else {
                    r = mid - 1;
                }
            }
            ans += l + 1;
        }
    }
    for (int x = 2; x <= N; x ++) {
        for (int y = 2; y <= M; y ++) {
            int l = -1, r = min(min(x - 2, N - x), min(y - 2, M - y));
            while (l < r) {
                int mid = l + r + 1 >> 1;
                if (check(x - 1 - mid, x + mid, y - 1 - mid, y + mid)) {
                    l = mid;
                } else {
                    r = mid - 1;
                }
            }
            ans += l + 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}