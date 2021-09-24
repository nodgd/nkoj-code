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

const int MAX_N = 200000 + 5;

int N, K;
i64 a[MAX_N], ans1;
int q[MAX_N], qh, qt, ah, ans2;
vector<int> s[MAX_N];

inline int get_min() {
    return ah < N && (qh == qt || a[ah + 1] <= a[q[qh]]) ? ++ ah : q[qh ++];
}

void dfs(int u, int l) {
    if (u <= N) {
        ans1 += a[u] * l;
        ans2 = max(ans2, l);
    } else {
        for (int v: s[u]) {
            dfs(v, l + 1);
        }
    }
}

int main() {
    N = read_i64(), K = read_i64();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_i64();
    }
    sort(a + 1, a + 1 + N);
    int u = N + 1;
    for (int n = N; n > 1; u ++) {
        for (int k = (n - 2) % (K - 1) + 2; k --; ) {
            int v = get_min();
            n --;
            a[u] += a[v];
            s[u].push_back(v);
        }
        q[qt ++] = u;
        n ++;
    }
    dfs(u - 1, 0);
    printf("%lld\n%d\n", ans1, ans2);
    return 0;
}