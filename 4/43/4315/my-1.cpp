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

int N, K, ans;
i64 M;
pair<int,int> a[MAX_N];

int main() {
    N = read_int64();
    K = read_int64();
    M = read_int64();
    for (int i = 1; i <= N; i ++) {
        a[i].second = read_int64();
        a[i].first = read_int64();
    }
    priority_queue<int> pq;
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        if (K) {
            if (a[i].first <= M) {
                ans ++;
                M -= a[i].first;
                pq.push(a[i].first - a[i].second);
                K --;
            }
        } else if (pq.size()) {
            if (pq.top() <= a[i].first - a[i].second) {
                if (a[i].second <= M) {
                    ans ++;
                    M -= a[i].second;
                }
            } else if (a[i].first - pq.top() <= M){
                M -= a[i].first - pq.top();
                ans ++;
                pq.pop();
                pq.push(a[i].first - a[i].second);
            }
        } else {
            if (a[i].second <= M) {
                ans ++;
                M -= a[i].second;
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}