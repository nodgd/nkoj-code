#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int64() {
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

const int MAX_N = 100000 + 5;

int N, M, Q;
int fath[MAX_N];
i64 B, b[70], dis[MAX_N];

int get_fath(int x) {
    if (fath[x] != x) {
        int fa = fath[x];
        fath[x] = get_fath(fath[x]);
        dis[x] ^= dis[fa];
    }
    return fath[x];
}

int main() {
    N = read_int64();
    M = read_int64();
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= M; i ++) {
        int x = read_int64();
        int y = read_int64();
        i64 z = read_int64();
        int fx = get_fath(x);
        int fy = get_fath(y);
        if (fx != fy) {
            fath[fx] = fy;
            dis[fx] = dis[x] ^ dis[y] ^ z;
        } else {
            z = z ^ dis[x] ^ dis[y];
            for (int j = 1; j <= B; j ++) {
                z = min(z, z ^ b[j]);
            }
            if (z) {
                // for (int j = 1; j <= B; j ++) {
                //     b[j] = min(b[j], b[j] ^ z);
                // }
                b[++ B] = z;
            }
        }
    }
    Q = read_int64();
    for (int i = 1; i <= Q; i ++) {
        int x = read_int64();
        int y = read_int64();
        int fx = get_fath(x);
        int fy = get_fath(y);
        i64 z = dis[x] ^ dis[y];
        for (int j = 1; j <= B; j ++) {
            z = min(z, z ^ b[j]);
        }
        printf("%lld\n", z);
    }
    return 0;
}