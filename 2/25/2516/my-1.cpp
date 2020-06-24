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
const int P0 = 479 << 21 | 1;
const int P1 = 119 << 23 | 1;
const int B0 = 9973;
const int B1 = 9967;

int N, Q;
int a[MAX_N];
int h0[MAX_N], b0[MAX_N];
int h1[MAX_N], b1[MAX_N];

bool check(int x, int y, int len) {
    int hx = (h0[x + len - 1] - P0 - 1ll * h0[x - 1] * b0[len]) % P0;
    int hy = (h0[y + len - 1] - P0 - 1ll * h0[y - 1] * b0[len]) % P0;
    if (hx != hy) {
        return false;
    }
    hx = (h1[x + len - 1] - P1 - 1ll * h1[x - 1] * b1[len]) % P1;
    hy = (h1[y + len - 1] - P1 - 1ll * h1[y - 1] * b1[len]) % P1;
    return hx == hy;
}

int main() {
    N = read_int();
    Q = read_int();
    b0[0] = b1[0] = 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        b0[i] = 1ll * b0[i - 1] * B0 % P0;
        b1[i] = 1ll * b1[i - 1] * B1 % P1;
        h0[i] = (1ll * h0[i - 1] * B0 + a[i]) % P0;
        h1[i] = (1ll * h1[i - 1] * B1 + a[i]) % P1;
    }
    while (Q --) {
        int x = read_int();
        int y = read_int();
        int r = N - max(x, y) + 1, l = x == y ? r : 0;
        while (l < r) {
            int mid = l + r + 1 >> 1;
            if (check(x, y, mid)) {
                l = mid;
            } else {
                r = mid - 1;
            }
        }
        printf("%d\n", l);
    }
    return 0;
}