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

typedef pair<int,int> p32;

const int MAX_N = 1000000 + 5;
const int MAX_A = 1 << 21 | 5;

int N, K, a[MAX_N], ans;
p32 f[MAX_A];

inline void umax(p32 &a, int b) {
    if (a.first < b) {
        a.second = a.first, a.first = b;
    } else if (a.second < b) {
        a.second = b;
    }
}
inline void umax(p32 &a, const p32 &b) {
    if (a.first < b.first) {
        if (a.first < b.second) {
            a.second = b.second, a.first = b.first;
        } else {
            a.second = a.first, a.first = b.first;
        }
    } else if (a.second < b.first) {
        a.second = b.first;
    } 
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        for (; 1 << K <= a[i]; K ++);
        umax(f[a[i]], i);
    }
    for (int m = 1; m < 1 << K; m <<= 1) {
        for (int k = 0; k < 1 << K; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                umax(f[i], f[i + m]);
            }
        }
    }
    for (int i = 1; i <= N - 2; i ++) {
        int x = a[i], y = 0;
        for (int j = K - 1; j >= 0; j --) {
            if ((~x >> j & 1) && f[y | 1 << j].second > i) {
                y |= 1 << j;
            }
        }
        ans = max(ans, x | y);
    }
    printf("%d\n", ans);
    return 0;
}