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

const int MAX_N = 100000 + 5;

int N, n0, n1, ans;
struct Group {
    int x, y, c;
    inline bool operator < (const Group &g) {
        return x < g.x || x == g.x && y < g.y;
    }
} a[MAX_N];
int f[MAX_N], bf[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        int y = read_int();
        if (x + y < N) {
            n0 ++;
            a[n0].x = x + 1;
            a[n0].y = N - x - y;
        }
    }
    sort(a + 1, a + 1 + n0);
    for (int i = 1; i <= n0; i ++) {
        if (!n1 || a[i].x != a[n1].x || a[i].y != a[n1].y) {
            a[++ n1] = a[i];
        }
        a[n1].c += a[n1].c < a[n1].y;
    }
    a[++ n1].x = N + 1;
    for (int i = 1; i <= n1; i ++) {
        for (int j = a[i].x; j >= 1; j -= j & -j) {
            f[i] = max(f[i], bf[j]);
        }
        f[i] += a[i].c;
        for (int j = a[i].x + a[i].y; j <= N + 1; j += j & -j) {
            bf[j] = max(bf[j], f[i]);
        }
    }
    printf("%d\n", N - f[n1]);
    return 0;
}