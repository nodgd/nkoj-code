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

const int MAX_N = 500000 + 5;
const double K = sqrt(1.25) - 0.5;      //0.618..

int N, n, a[MAX_N], b[MAX_N], c[MAX_N];
long long ans;

int get_pair(int x) {
    int y = x * K;
    if (x == ceil(y * (1 + K)) && get_pair(y) == x) {
        return y;
    } else {
        return ceil(x * (1 + K));
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = b[i] = read_int();
    }
    sort(b + 1, b + 1 + N);
    n = unique(b + 1, b + 1 + N) - b - 1;
    for (int i = 1; i <= N; i ++) {
        int x = a[i];
        int y = get_pair(x);
        ans += i - 1;
        int j = lower_bound(b + 1, b + 1 + n, y) - b;
        ans -= c[j];
        j = lower_bound(b + 1, b + 1 + n, x) - b;
        c[j] ++;
        printf("%lld\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}