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

typedef long long i64;
const int MAX_N = 100000 + 5;

int N, L, R;
int a[MAX_N << 1], cnt[MAX_N], vis[MAX_N];
i64 ans[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N * 2 - 2; i ++) {
        cnt[read_int()] ++;
    }
    for (int i = 1, c = 0; i < N; i ++) {
        R += cnt[i] > 0;
        if (c < i && c + cnt[i] >= i) {
            L ++, vis[i] = 1;
        }
        c += cnt[i];
        if (c < i) {
            for (int j = 1; j < N; j ++) {
                printf("-1%c", j + 1 < N ? ' ' : '\n');
            }
            return 0;
        }
    }
    int x = N - 1, c = 0;
    i64 s = 0;
    for (int i = L, y = 1; i <= R; i ++) {
        if (i > L) {
            for (; vis[y] || !cnt[y]; y ++);
            vis[y] = 1;
            if (y > x) c --, s -= y;
        }
        for (; x && c + (cnt[x] - vis[x]) <= i; x --) {
            s += 1ll * (cnt[x] - vis[x]) * x;
            c += (cnt[x] - vis[x]);
        }
        ans[i] = s + 1ll * (i - c) * x;
    }
    for (int i = 1; i < N; i ++) {
        if (i < L || i > R) ans[i] = -1;
        printf("%lld%c", ans[i], i + 1 < N ? ' ' : '\n');
    }
    return 0;
}