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

const int MAX_N = 50000 + 5;
const int MAX_M = 200000 + 5;

int N, M, A;
int a[MAX_N], ra[MAX_N], anext[MAX_N], alast[MAX_N], c[MAX_N];
int ql[MAX_M], qr[MAX_M], qnext[MAX_M], qans[MAX_M], qlast[MAX_N];

void quick_sort(int l, int r) {
    int i = l, j = r, m = ra[i + j >> 1], t;
    while (i <= j) {
        for (; ra[i] < m; i ++);
        for (; ra[j] > m; j --);
        if (i <= j) {
            t = ra[i], ra[i] = ra[j], ra[j] = t;
            i ++, j --;
        }
    }
    if (l < j) quick_sort(l, j);
    if (i < r) quick_sort(i, r);
}
int binary_search(int x) {
    int l = 1, r = A;
    while (l < r) {
        int mid = l + r >> 1;
        if (ra[mid] < x) {
            l = mid + 1;
        } else {
            r = mid;
        }
    }
    return l;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        ra[i] = a[i];
    }
    quick_sort(1, N);
    for (int i = 1; i <= N; i ++) {
        if (ra[i] != ra[A]) {
            ra[++ A] = ra[i];
        }
    }
    for (int i = N; i >= 1; i --) {
        a[i] = binary_search(a[i]);
        anext[i] = alast[a[i]];
        alast[a[i]] = i;
    }
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        ql[i] = read_int();
        qr[i] = read_int();
        qnext[i] = qlast[ql[i]];
        qlast[ql[i]] = i;
    }
    for (int i = 1; i <= A; i ++) {
        for (int j = alast[i]; j <= N; j += j & -j) {
            c[j] ++;
        }
    }
    for (int l = 1; l <= N; l ++) {
        for (int i = qlast[l]; i; i = qnext[i]) {
            int t = 0;
            for (int j = qr[i]; j >= 1; j -= j & -j) {
                t += c[j];
            }
            qans[i] = t;
        }
        for (int j = l; j <= N; j += j & -j) {
            c[j] --;
        }
        if (anext[l]) {
            for (int j = anext[l]; j <= N; j += j & -j) {
                c[j] ++;
            }
        }
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d\n", qans[i]);
    }
    return 0;
}