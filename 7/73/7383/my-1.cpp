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

const int MAX_N = 1000000 + 5;

int N, M;
i64 S, ak[MAX_N], ab[MAX_N], av[MAX_N];

bool check(i64 x) {
    for (int i = 1; i <= N; i ++) {
        av[i] = max(0ll, ak[i] * x + ab[i]);
    }
    nth_element(av + 1, av + 1 + N - M, av + 1 + N);
    i64 t = 0;
    for (int i = N; i > N - M; i --) {
        if ((t += av[i]) >= S) {
            return true;
        }
    }
    return false;
}

int main() {
    N = read_i64();
    M = read_i64();
    S = read_i64();
    i64 l = 0, r = 1e12;
    for (int i = 1; i <= N; i ++) {
        ak[i] = read_i64();
        ab[i] = read_i64();
        if (ak[i] > 0) {
            r = min(r, (S - ab[i]) / ak[i]);
        }
    }
    if (check(0)) {
        printf("0\n");
        return 0;
    }
    while (l < r) {
        i64 mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%lld\n", l);
    return 0;
}