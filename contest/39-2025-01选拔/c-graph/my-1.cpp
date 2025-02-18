#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline u64 read_int() {
    u64 x = 0;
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
const int MAX_K = 50 + 5;

int N, K, Ty;
int f[MAX_N], s[MAX_N];
u64 ans, ek, e[MAX_K];

int get_f(int x) {
    return f[x] == x ? x : f[x] = get_f(f[x]);
}

int main() {
    N = read_int(), K = read_int(), Ty = read_int();
    ek = (1ull << K + 1) - 1;
    for (int x = 1; x <= N; x ++) {
        u64 e1 = read_int(), e2 = read_int();
        e1 = (e1 ^ ans * Ty) << 1;
        e2 = (e2 ^ ans * Ty) << 1;
        int k = min(K, x - 1);
        for (int i = 1, y; i <= k; i ++) {
            if (e1 >> i & 1) e1 |= 1ull << x - get_f(x - i);
            if (e2 >> i & 1) e2 |= 1ull << x - get_f(x - i);
        }
        f[x] = x, s[x] = 1, e[0] = 1;
        for (int i = 1; i <= k; i ++) {
            if (e2 >> i & 1) e[0] |= e[i];
        }
        for (int i = 1; i <= k; i ++) {
            if (e[i] & e1) e[i] |= e[0];
        }
        ans = 0;
        for (int i = 1, y; i <= k; i ++) {
            if ((e[i] & 1) && (e[0] >> i & 1)) {
                ans |= 1ull << i - 1;
                if (s[y = x - i]) f[y] = x, s[x] += s[y], s[y] = 0;
            }
        }
        printf("%llu\n", ans);
        for (int i = k; i >= 0; i --) {
            e[i + 1] = e[i] << 1 & ek;
        }
    }
    return 0;
}