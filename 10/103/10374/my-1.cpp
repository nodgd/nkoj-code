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

const int MAX_N = 500000 + 5;

inline u64 mul(u64 a, u64 b) {
    const u64 M = (1ull << 61) - 1;
    u64 c = 0, i = 0;
    for (; i < 60; a >>= 4, i += 4) {
        c ^= a & 1 ? b << 0 : 0;
        c ^= a & 2 ? b << 1 : 0;
        c ^= a & 4 ? b << 2 : 0;
        c ^= a & 8 ? b << 3 : 0;
        b = (b << 4 & M) ^ (b >> 57 & 15);
    }
    c ^= a ? b : 0;
    return c >> 61 ^ c & M;
}

int N, Q, LG;
u64 a[MAX_N], b[MAX_N], p[MAX_N];

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    p[0] = 1, p[1] = 114514998244353ull;
    for (int i = 2; i <= N; i ++) {
        p[i] = mul(p[i - 1], p[1]);
    }
    for (int i = N; i >= 1; i --) {
        b[i] = mul(b[i + 1], p[1]) ^ a[i];
    }
    for (int i = 1; i <= Q; i ++) {
        int l1 = read_int(), r1 = read_int();
        int l2 = read_int(), r2 = read_int();
        int l3 = read_int(), r3 = read_int();
        int l = 0, r = min(r1 - l1 + 1, r3 - l3 + 1);
        while (l < r) {
            int mid = l + r + 1 >> 1;
            u64 tmp = (b[l1] ^ b[l2] ^ b[l3]) ^ mul(b[l1 + mid] ^ b[l2 + mid] ^ b[l3 + mid], p[mid]);
            if (tmp) {
                r = mid - 1;
            } else {
                l = mid;
            }
        }
        r = l < r3 - l3 + 1 && (l == r1 - l1 + 1 || (a[l1 + l] ^ a[l2 + l]) < a[l3 + l]);
        printf(r ? "Yes\n" : "No\n");
    }
    return 0;
}