#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 20 + 5;
const int MAX_2N = 1 << 20 | 5;
int n, n4, N, w[MAX_N];
i64 d[MAX_2N];

inline i64 get_dis(const vector<int> &a, const vector<int> &b) {
    register i64 d = 0, t;
    register int i = 0;
    for (; i < n4; i += 4) {
        t = a[i + 0] - b[i + 0], d += t * t;
        t = a[i + 1] - b[i + 1], d += t * t;
        t = a[i + 2] - b[i + 2], d += t * t;
        t = a[i + 3] - b[i + 3], d += t * t;
    }
    for (; i < n; i ++) {
        t = a[i] - b[i], d += t * t;
    }
    return d;
}

vector<int> solve(int n_, const vector<vector<int>> &A) {
    n = n_;
    N = 1 << n;
    n4 = n - (n & 3);
    i64 d0 = 1e18;
    for (int i = 1; i < N; i ++) {
        d[i] = get_dis(A[i], A[0]);
        d0 = min(d0, d[i]);
    }
    for (int i = 1, j = 0; i < N; i ++) {
        if (d[i] == d0) {
            w[j ++] = i;
        }
    }
    vector<int> p(1 << n);
    p[0] = 0;
    for (int i = 1; i < N; i ++) {
        for (int j = 0; j < n; j ++) {
            if (get_dis(A[i], A[w[j]]) < d[i]) {
                p[i] |= 1 << j;
            }
        }
    }
    return p;
}
