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
const int MAX_SEG = 1 << 18 | 5;

int N, Q;
struct Item {
    int b, i, ab;
    bool operator < (const Item &t) {
        return b > t.b || b == t.b && i < t.i;
    }
} a[MAX_N];
int pos[MAX_N];
i64 ans;

void solve() {
    priority_queue<pair<int,int>> pq;
    ans = 0;
    for (int i = N; i >= 1; i --) {
        ans -= a[i].b;
        pq.push(make_pair(a[i].ab, i));
        if (i & 1) {
            auto tmp = pq.top();
            pq.pop();
            ans += tmp.first;
        }
    }
    printf("%lld\n", ans);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].ab = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        a[i].b = read_int();
        a[i].i = i;
        a[i].ab += a[i].b;
    }
    sort(a + 1, a + 1 + N);
    for (int i = 1; i <= N; i ++) {
        pos[a[i].i] = i;
    }

    solve();
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int j = read_int(), v = read_int();
        j = pos[j];
        a[j].ab = v + a[j].b;
        solve();
    }
    return 0;
}