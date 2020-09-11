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

int N;
long long ans;
unordered_map<int,int> cnt;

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
        int x = read_int();
        int y = get_pair(x);
        ans += i - 1;
        if (cnt.count(y)) {
            ans -= cnt[y];
        }
        if (cnt.count(x)) {
            cnt[x] ++;
        } else {
            cnt[x] = 1;
        }
        printf("%lld\n", ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}