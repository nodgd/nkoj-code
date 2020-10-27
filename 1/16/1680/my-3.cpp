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

const int MAX_N = 1000000 + 5;

int N, a[MAX_N], b[MAX_N], c[MAX_N], x[MAX_N], y[MAX_N];
long long ans;

void merge_sort(int l, int r) {
    if (l == r) return;
    int mid = l + r >> 1;
    merge_sort(l, mid), merge_sort(mid + 1, r);
    for (register int i = l, j = mid + 1, k = l; k <= r; ) {
        if (i <= mid && (j > r || x[i] < x[j])) {
            y[k ++] = x[i ++];
        } else {
            ans += i - l;
            y[k ++] = x[j ++];
        }
    }
    for (register int i = l; i <= r; i ++) x[i] = y[i];
}

int main() {
    N = read_int();
    for (register int i = 1; i <= N; i ++) a[i] = read_int();
    for (register int i = 1; i <= N; i ++) b[i] = read_int();
    for (register int i = 1; i <= N; i ++) c[i] = read_int();
    for (register int i = 1; i <= N; i ++) x[a[i]] = b[i];
    merge_sort(1, N);
    for (register int i = 1; i <= N; i ++) x[a[i]] = c[i];
    merge_sort(1, N);
    for (register int i = 1; i <= N; i ++) x[b[i]] = c[i];
    merge_sort(1, N);
    ans -= N * (N - 1ll) >> 1;
    printf("%lld\n", ans >> 1);
    return 0;
}