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

const int MAX_N = 2000000 + 5;

int N, K, A;
int a[MAX_N], av[MAX_N], ap[MAX_N];
int f[MAX_N], c[MAX_N];

bool check(int s) {
    for (int i = 1, j = A; i <= A; i ++) {
        for (; j >= 1 && av[i] + av[j] > s; j --);
        ap[i] = j;
    }
    for (int i = 1; i <= A; i ++) c[i] = 0;
    for (int i = 1; i <= N; i ++) {
        int fi = 0;
        for (int j = ap[a[i]]; j >= 1; j -= j & -j) {
            fi = max(fi, c[j]);
        }
        f[i] = ++ fi;
        if (fi >= K && ap[a[i]] >= 1) {
            return true;
        }
        for (int j = a[i]; j <= A; j += j & -j) {
            c[j] = max(c[j], fi);
        }
    }
    return false;
}

int main() {
    N = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        av[i] = a[i];
    }
    sort(av + 1, av + 1 + N);
    A = unique(av + 1, av + 1 + N) - av - 1;
    for (int i = 1; i <= N; i ++) {
        a[i] = lower_bound(av + 1, av + 1 + A, a[i]) - av;
    }
    for (int i = 1; i <= N && a[1] != 1; i ++) {
        if (a[i] == 1) {
            reverse(a + 1, a + i);
            reverse(a + i, a + N + 1);
            reverse(a + 1, a + N + 1);
        }
    }
    int l = 2, r = av[A] * 2;
    while (l < r) {
        int mid = 1ll * l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%d\n", l);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}