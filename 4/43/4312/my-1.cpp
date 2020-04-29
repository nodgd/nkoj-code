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

const int MAX_N = 300000 + 5;

int N, K;
int a[MAX_N];
long long ans;

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    priority_queue<pair<int, int>> pq;
    for (int i = 1; i <= K + N; i ++) {
        if (i <= N) {
            pq.push(make_pair(a[i], i));
        }
        if (i > K) {
            int j = pq.top().second;
            pq.pop();
            ans += 1ll * a[j] * (i - j);
        }
    }
    printf("%lld\n", ans);
    return 0;
}