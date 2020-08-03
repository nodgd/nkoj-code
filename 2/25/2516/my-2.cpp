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

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 200000 + 5;

int N, Q;
int a[MAX_N], sa[MAX_N], rk[MAX_N];
int lg2[MAX_N], hei[20][MAX_N];

void calcul_sa() {
    static int cnt[MAX_N], sb[MAX_N], rk_[MAX_N];
    int i, j, k, m, *rko = rk, *rkn = rk_;
    for (i = 1; i <= N; i ++) sa[i] = i;
    sort(sa + 1, sa + 1 + N, [&] (int i, int j) { return a[i] < a[j]; });
    for (i = 1, k = 0; i <= N; i ++) rk[sa[i]] = k += a[sa[i]] != a[sa[i - 1]];
    for (m = 1; m < N && k < N; m <<= 1) {
        for (j = 1; j <= m; j ++) sb[j] = N - m + j;
        for (i = 1; i <= N; i ++) if (sa[i] > m) sb[j ++] = sa[i] - m;
        for (i = 1; i <= N; i ++) cnt[rko[i]] ++;
        for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
        for (i = N; i >= 1; i --) sa[cnt[rko[sb[i]]] --] = sb[i];
        for (i = 1; i <= k; i ++) cnt[i] = 0;
        for (i = 1, k = 0; i <= N; i ++) rkn[sa[i]] = k +=
            rko[sa[i]] != rko[sa[i - 1]] || rko[sa[i] + m] != rko[sa[i - 1] + m];
        swap(rko, rkn);
    }
    if (rko != rk) for (i = 1; i <= N; i ++) rk[i] = rko[i];
}
void calcul_hei() {
    for (int i = 1, k = 0; i <= N; i ++) {
        int j = sa[rk[i] - 1];
        for (k -= k > 0; a[i + k] == a[j + k]; k ++);
        hei[0][rk[i]] = k;
    }
    for (int i = 2; i <= N; i ++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    for (int j = 1; j <= lg2[N]; j ++) {
        int *h0 = hei[j - 1], *h1 = hei[j];
        for (int i = 1; i + (1 << j) - 1 <= N; i ++) {
            h1[i] = min(h0[i], h0[i + (1 << j - 1)]);
        }
    }
}

int main() {
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    calcul_sa();
    calcul_hei();
    while (Q --) {
        int x = read_int(), l = rk[x];
        int y = read_int(), r = rk[y];
        if (x == y) {
            write_int(N - x + 1);
            write_char('\n');
            // printf("%d\n", N - x + 1);
        } else {
            swap(l, l < r ? l : r);
            x = lg2[r - l];
            y = min(hei[x][l + 1], hei[x][r - (1 << x) + 1]);
            write_int(y);
            write_char('\n');
            // printf("%d\n", y);
        }
    }
    write_flush();
    return 0;
}