#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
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

int main() {
    mt19937 Rand(9004);
    int N = read_int();
    static i64 ans, a[1000000 + 5];
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    shuffle(a + 1, a + 1 + N, Rand);
    unordered_set<i64> sa;
    for (int k = 1; k <= 10 && clock() < 4500; k ++) {
        if (sa.count(a[k])) {
            continue;
        }
        sa.insert(a[k]);
        i64 x = a[k];
        vector<i64> p, q;
        if (~x & 1) {
            p.push_back(2), q.push_back(0);
            for (; ~x & 1; x >>= 1, q.back() ++);
        }
        for (i64 i = 3; i * i <= x && i <= 1e7; i +=2) {
            if (x % i == 0) {
                p.push_back(i), q.push_back(0);
                for (; x % i == 0; x /= i, q.back() ++);
            }
        }
        if (x > 1) {
            p.push_back(x), q.push_back(1);
        }
        int m = p.size();
        x = a[k];
        vector<i64> d;
        function<void(int, i64)> dfs = [&] (int i, i64 t) -> void {
            if (i < 0) {
                d.push_back(t);
            } else {
                for (int j = 0; j <= q[i]; j ++, t *= p[i]) {
                    dfs(i - 1, t);
                }
            }
        };
        dfs(m - 1, 1);
        sort(d.begin(), d.end());
        int n = d.size();
        vector<int> c(n, 0);
        auto gcd = [] (i64 x, i64 y) -> i64 {
            for (i64 t; y; t = x, x = y, y = t % x);
            return x;
        };
        for (int i = 1; i <= N; i ++) {
            i64 t = gcd(x, a[i]);
            int j = lower_bound(d.begin(), d.end(), t) - d.begin();
            c[j] ++;
        }
        // printf("c=");
        // for (int t: c) printf("%d,", t);
        // printf("\n");
        for (int i = 0; i < m; i ++) {
            for (int j0 = n - 1, j1 = n - 1; j0 >= 0; j0 --) {
                for (; j0 < j1 && (d[j1] % p[i] || d[j0] < d[j1] / p[i]); j1 --);
                if (d[j0] * p[i] == d[j1]) {
                    c[j0] += c[j1];
                }
            }
        }
        // printf("x=%lld,m=%d,n=%d\n", x, m, n);
        // printf("pq=");
        // for (int i = 0; i < m; i ++) printf("(%lld,%d)", p[i], q[i]);
        // printf("\n");
        // printf("d=");
        // for (i64 t: d) printf("%lld,", t);
        // printf("\n");
        // printf("c=");
        // for (int t: c) printf("%d,", t);
        // printf("\n");
        for (int i = 0; i < n; i ++) {
            if (c[i] >= N + 1 >> 1) {
                ans = max(ans, d[i]);
            }
        }
        // printf("\n\n");
    }
    printf("%lld\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}