#include <bits/stdc++.h>

typedef long long i64;
typedef __int128_t i128;

const int BUFFER_SIZE = 1 << 20;
const int MAX_N = 40000000 + 5;

char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
int N, Ty, n;
i64 s[MAX_N];
int p[MAX_N];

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

int main() {
    N = read_int();
    Ty = read_int();
    if (Ty == 0) {
        for (int i = 1; i <= N; i ++) {
            s[i] = read_int() + s[i - 1];
        }
    } else {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        int b1 = read_int();
        int b2 = read_int();
        int m = read_int();
        int i = 1;
        for (int j = 1; j <= m; j ++) {
            int p = read_int();
            int l = read_int();
            int r = read_int();
            r = r - l + 1;
            for (; i <= p; i ++) {
                s[i] = s[i - 1] + (b1 & 0x3fffffff) % r + l;
                int b3 = x * b2 + y * b1 + z;
                b2 = b3;
                b1 = b2;
            }
        }
    }
    if (1) {
        p[0] = 0;
        p[++ n] = 1;
        i64 last_sum = s[1];
        i64 last_s = s[1];
        for (int i = 2; i <= N; i ++) {
            if (s[i] - last_s >= last_sum) {
                last_sum = s[i] - last_s;
                last_s = s[i];
                p[++ n] = i;
            }
        }
        p[n] = N;
    }
    for (int i = 0; i <= n; i ++) {
        printf("%d%c", p[i], i < n ? ',' : '\n');
    }
    for (int i = n - 1; i >= 1; i --) {
        for (int j = i; j < n; j ++) {
            i64 last_s = s[p[j - 1]];
            i64 next_s = s[p[j + 1]];
            int pj = p[j];
            while (s[pj + 1] - last_s <= next_s - s[pj + 1]) {
                pj ++;
            }
            if (pj != p[j]) {
                p[j] = pj;
            } else {
                break;
            }
        }
    }
    for (int i = 0; i <= n; i ++) {
        printf("%d%c", p[i], i < n ? ',' : '\n');
    }
    i128 ans = 0;
    for (int i = 1; i <= n; i ++) {
        i128 tmp = s[p[i - 1]] - s[p[i]];
        ans += tmp * tmp;
    }
    const i64 e18 = 1000000000000000000ll;
    if (ans > e18) {
        printf("%lld%018lld\n", (i64)(ans / e18), (i64)(ans % e18));
    } else {
        printf("%lld\n", (i64)ans);
    }
    return 0;
}