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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

typedef double f64;
const int MAX_N = 200000 + 5;
const int MAX_M = 50000 + 5;
const int MAX_L = 250000 + 5;

int N, M, L;
char a[MAX_L], *b;
f64 ap[MAX_N][10], as[MAX_N];
int sa[MAX_L], rk[MAX_L], h[20][MAX_L], *hei = h[0], lg[MAX_L];

void get_sa() {
    static int cnt[MAX_L], wp[MAX_L], rk_[MAX_L];
    int i, j, k = '9' - ' ', *rko = rk, *rkn = rk_;
    for (i = 1; i <= L; i ++) cnt[a[i] - ' '] ++;
    for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
    for (i = L; i >= 1; i --) sa[cnt[a[i] - ' '] --] = i;
    for (i = 0; i <= k; i ++) cnt[i] = 0;
    for (i = 1, k = 0; i <= L; i ++) rk[sa[i]] = k += a[sa[i]] != a[sa[i - 1]];
    for (int m = 1; m < L && k < L; m <<= 1) {
        for (j = 1; j <= m; j ++) wp[j] = L - m + j;
        for (i = 1; i <= L; i ++) if (sa[i] > m) wp[j ++] = sa[i] - m;
        for (i = 1; i <= L; i ++) cnt[rko[i]] ++;
        for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
        for (i = L; i >= 1; i --) sa[cnt[rko[wp[i]]] --] = wp[i];
        for (i = 0; i <= k; i ++) cnt[i] = 0;
        for (i = 1, k = 0; i <= L; i ++) rkn[sa[i]] = k += rko[sa[i]] != rko[sa[i - 1]] || rko[sa[i] + m] != rko[sa[i - 1] + m];
        swap(rko, rkn);
    }
    if (rko != rk) for (i = 1; i <= L; i ++) rk[i] = rko[i];
}
void get_hei() {
    for (int i = 1, k = 0; i <= L; i ++) {
        int j = sa[rk[i] - 1];
        for (k -= k > 0; a[i + k] == a[j + k]; k ++);
        hei[rk[i]] = k;
    }
    for (int i = 2; i <= L; i ++) {
        lg[i] = lg[i >> 1] + 1;
    }
    for (int j = 1; 1 << j <= L; j ++) {
        int *h0 = h[j], *h1 = h[j - 1], t = 1 << j - 1;
        for (int i = N - (1 << j) + 1; i >= 1; i --) {
            h0[i] = min(h1[i], h1[i + t]);
        }
    }
}
inline int get_lcp(int i, int j) {
    if (i == j) return L - i + 1;
    i = rk[i], j = rk[j];
    if (i > j) swap(i, j);
    int k = lg[j - i + 1];
    int res = min(h[k][i], h[k][j - (1 << k) + 1]);
    return res;
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        int t = -1, k = -1;
        for (int j = 0; j < 10; j ++) {
            int p = read_int();
            ap[i][j] = p * 1e-9;
            if (t < p) t = p, k = j;
        }
        a[i] = '0' + k;
        as[i] = as[i - 1] + log(t * 1e-9);
    }
    b = a + N + 1;
    read_string(b + 1);
    a[N + 1] = ' ', L = N + M + 1;
    get_sa();
    get_hei();
    for (int i = 0; i <= N - M; i ++) {
        f64 res = 1;
        for (int j = 1, d; j <= M && res > 1e-12; j += d + 1) {
            int k = i + j;
            d = get_lcp(k, N + 1 + j);
            res *= exp(as[k + d - 1] - as[k - 1]);
            if (j + d <= M) res *= ap[k + d][b[j + d] - '0'];
        }
        printf("%.20lf\n", res);
    }
    return 0;
}