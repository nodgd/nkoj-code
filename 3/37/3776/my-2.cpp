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

const int MAX_N = 200000 + 5;

int N, M, n;
int q[MAX_N][3], a[MAX_N], v[MAX_N], c[MAX_N];
i64 s[MAX_N];

void quick_sort(int l, int r) {
    int i = l, j = r;
    int m = v[l + r >> 1], t;
    while (i <= j) {
        for (; v[i] < m; i ++);
        for (; m < v[j]; j --);
        if (i <= j) {
            t = v[i], v[i] = v[j], v[j] = t;
            i ++, j --;
        }
    }
    if (l < j) quick_sort(l, j);
    if (i < r) quick_sort(i, r);
}
inline int binary_search(int val) {
    int l = 1, r = n;
    while (l < r) {
        int mid = l + r >> 1;
        if (v[mid] < val) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    return l;
}

inline void bit__modify(int pos, int val) {
    int pval = pos * val;
    for (int j = binary_search(pos); j <= n; j += j & -j) {
        c[j] += val;
        s[j] += pval;
    }
}
inline void bit__query(int pos, int &cnt, i64 &sum) {
    for (int j = binary_search(pos) - 1; j >= 1; j -= j & -j) {
        cnt -= c[j];
        sum += s[j];
    }
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        q[i][0] = op;
        q[i][1] = read_int();
        q[i][2] = v[i] = read_int();
    }
    quick_sort(1, M + 1);
    v[0] = -1e9;
    for (int i = 1; i <= M + 1; i ++) {
        if (v[i] != v[n]) {
            v[++ n] = v[i];
        }
    }
    bit__modify(0, N);
    for (int i = 1; i <= M; i ++) {
        int op = q[i][0], x = q[i][1], y = q[i][2];
        if (op == 'U') {
            bit__modify(a[x], -1);
            bit__modify(a[x] = y, 1);
        } else {
            int cnt = N;
            i64 sum = 0;
            bit__query(y, cnt, sum);
            if (cnt >= x || sum >= 1ll * (x - cnt) * y) {
                printf("TAK\n");
            } else {
                printf("NIE\n");
            }
        }
    }
    return 0;
}