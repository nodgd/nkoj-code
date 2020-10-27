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

const int MAX_N = 250000 + 5;

int N, K, a[MAX_N];
i64 as[MAX_N], f[MAX_N], fv[MAX_N], ans;
deque<int> q;

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        as[i] = as[i - 1] + max(a[i], 0);
    }
    f[1] = a[1];
    for (int i = 2; i <= N; i ++) {
        fv[i - 2] = f[i - 2] + a[i - 1] - as[i - 1];
        for (; !q.empty() && fv[q.back()] <= fv[i - 2]; q.pop_back());
        q.push_back(i - 2);
        for (; i - q.front() > K; q.pop_front());
        f[i] = fv[q.front()] + as[i - 1] + a[i];
        f[i] = i <= K && f[i] < as[i - 1] + a[i] ? as[i - 1] + a[i] : f[i];
        ans = max(ans, f[i]);
        ans = max(ans, f[i] + a[i + 1]);
    }
    printf("%lld\n", ans);
    return 0;
}