#include <stdio.h>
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

typedef pair<int, int> p32;

const int MAX_N = 100000 + 5;

int N, M;
p32 a[MAX_N], b[MAX_N];
multiset<int> s;
long long ans;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].second = read_int();
        a[i].first = read_int();
    }
    for (int i = 1; i <= M; i ++) {
        b[i].second = read_int();
        b[i].first = read_int();
    }
    sort(a + 1, a + 1 + N);
    sort(b + 1, b + 1 + M);
    for (int i = N, j = M; i >= 1; i --) {
        for (; j >= 1 && b[j].first >= a[i].first; j --) {
            s.insert(b[j].second);
        }
        auto it = s.lower_bound(a[i].second);
        if (it == s.end()) {
            ans = -1;
            break;
        }
        ans += *it;
        s.erase(it);
    }
    printf("%lld\n", ans);
    return 0;
}