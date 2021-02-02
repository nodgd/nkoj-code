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

const int MAX_N = 100000 + 5;

int N;
i64 K, a[MAX_N], bv[MAX_N];
int n, bl[MAX_N];
unordered_map<i64, vector<int>> p;
pair<int,int> ans;

inline i64 gcd(i64 a, i64 b) {
    for (i64 t; b; t = a, a = b, b = t % a);
    return a;
}

int main() {
    N = read_i64();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_i64();
    }
    K = read_i64();
    ans = make_pair(N + 1, N + 1);
    i64 x = 0;
    p[0].push_back(0);
    for (int i = 1; i <= N; i ++) {
        p[x ^= a[i]].push_back(i);
        for (int j = 1; j <= n; j ++) {
            bv[j] = gcd(bv[j], a[i]);
        }
        n ++, bl[n] = i, bv[n] = a[i];
        int n_ = 1;
        for (int j = 2; j <= n; j ++) {
            if (n_ == 0 || bv[j] != bv[n_]) {
                n_ ++, bl[n_] = bl[j], bv[n_] = bv[j];
            }
        }
        n = n_;
        if (K % a[i] == 0 && K / a[i] == a[i]) {
            ans = min(ans, make_pair(i, i));
        }
        for (int j = 1; j < n; j ++) {
            if (K % bv[j] == 0) {
                i64 y = K / bv[j] ^ x;
                if (p.count(y)) {
                    vector<int> &py = p[y];
                    int k = lower_bound(py.begin(), py.end(), bl[j] - 1) - py.begin();
                    if (k < (int) py.size() && py[k] < bl[j + 1]) {
                        ans = min(ans, make_pair(py[k] + 1, i));
                    }
                }
            }
        }
    }
    if (ans.first <= N) {
        printf("%d %d\n", ans.first, ans.second);
    } else {
        printf("no solution\n");
    }
    return 0;
}