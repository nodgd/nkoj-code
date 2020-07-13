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

int N, M;
int fath[MAX_N], siz[MAX_N], ex[MAX_N], ey[MAX_N];
i64 ans[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
        siz[i] = 1;
    }
    for (int i = 1; i <= M; i ++) {
        ex[i] = read_int();
        ey[i] = read_int();
    }
    for (int i = M; i >= 1; i --) {
        ans[i - 1] = ans[i];
        int x = get_fath(ex[i]);
        int y = get_fath(ey[i]);
        if (x != y) {
            ans[i - 1] += 1ll * siz[x] * siz[y];
            fath[x] = y;
            siz[y] += siz[x];
        }
    }
    for (int i = 1; i <= M; i ++) {
        printf("%lld\n", ans[0] - ans[i]);
    }
    return 0;
}