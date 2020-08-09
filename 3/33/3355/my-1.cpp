#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_i64() {
    i64 x = 0;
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

int N;
i64 a[MAX_N], b[MAX_N], c[MAX_N];

int main() {
    int T = read_i64();
    while (T --) {
        int N = read_i64();
        for (int i = 1; i <= N; i ++) a[i] = read_i64();
        for (int i = 1; i <= N; i ++) b[i] = read_i64();
        i64 ans = 0, s = 1;
        for (int k = 0; k <= 61; k ++, s = s << 1 | 1) {
            int cnt[2] = {0, 0};
            for (int i = 1; i <= N; i ++) cnt[a[i] >> k & 1] ++;
            cnt[1] += cnt[0];
            for (int i = N; i >= 1; i --) c[cnt[a[i] >> k & 1] --] = a[i];
            for (int i = 1; i <= N; i ++) a[i] = c[i];
            cnt[0] = cnt[1] = 0;
            for (int i = 1; i <= N; i ++) cnt[b[i] >> k & 1] ++;
            cnt[1] += cnt[0];
            for (int i = N; i >= 1; i --) c[cnt[b[i] >> k & 1] --] = b[i];
            for (int i = 1; i <= N; i ++) b[i] = c[i];
            int l = 1, r = 1, p = 1, t = 0;
            for (int i = N; i >= 1; i --) {
                for (; l <= N && (a[i] & s) + (b[l] & s) < 1ll << k; l ++);
                for (; r <= N && (a[i] & s) + (b[r] & s) < 2ll << k; r ++);
                for (; p <= N && (a[i] & s) + (b[p] & s) < 3ll << k; p ++);
                t += r - l + N + 1 - p;
            }
            ans |= (t & 1ll) << k;
            t = 1;
            for (int i = 1; i <= N && t; i ++) t &= a[i] < 1ll << k;
            for (int i = 1; i <= N && t; i ++) t &= b[i] < 1ll << k;
            if (t) break;
        }
        printf("%lld\n", ans);
    }
    return 0;
}