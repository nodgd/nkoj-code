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

const int MAX_N = 90000 + 5;
const int MAX_L = 300000 + 5;

int N, M, L, lgL;
int al[MAX_N], ar[MAX_N];
int s[MAX_L], sa[MAX_L], rk[MAX_L], h[20][MAX_L], *hei = h[0];
int b[MAX_L], br[MAX_L], blast[MAX_N], bc[MAX_L], bans[MAX_N];
int ql[MAX_N], qr[MAX_N], qans[MAX_N], qnext[MAX_N], qlast[MAX_L];

void get_sa() {
    static int cnt[MAX_L], wp[MAX_L], r[MAX_L];
    int i, j, k = 110000, *rk0 = rk, *rk1 = r;
    for (i = 1; i <= L; i ++) cnt[s[i]] ++;
    for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
    for (i = L; i >= 1; i --) sa[cnt[s[i]] --] = i;
    for (i = 0; i <= k; i ++) cnt[i] = 0;
    for (i = 1, k = 0; i <= L; i ++) rk[sa[i]] = k += s[sa[i]] != s[sa[i - 1]];
    for (int m = 1; m < L && k < L; m <<= 1) {
        for (j = 1; j <= m; j ++) wp[j] = L - m + j;
        for (i = 1; i <= L; i ++) if (sa[i] > m) wp[j ++] = sa[i] - m;
        for (i = 1; i <= L; i ++) cnt[rk0[i]] ++;
        for (i = 1; i <= k; i ++) cnt[i] += cnt[i - 1];
        for (i = L; i >= 1; i --) sa[cnt[rk0[wp[i]]] --] = wp[i];
        for (i = 0; i <= k; i ++) cnt[i] = 0;
        for (i = 1, k = 0; i <= L; i ++) rk1[sa[i]] = k += rk0[sa[i]] != rk0[sa[i - 1]] || rk0[sa[i] + m] != rk0[sa[i - 1] + m];
        swap(rk0, rk1);
    }
    if (rk0 != rk) for (i = 1; i <= L; i ++) rk[i] = rk0[i];
}
void get_hei() {
    for (int i = 1, k = 0; i <= L; i ++) {
        int j = sa[rk[i] - 1];
        for (k -= k > 0; s[i + k] == s[j + k]; k ++);
        hei[rk[i]] = k;
    }
    for (lgL = 0; 1 << lgL + 1 <= L; lgL ++);
    for (int j = 1; j <= lgL; j ++) {
        int *h0 = h[j - 1], *h1 = h[j], m = 1 << j - 1;
        for (int i = L - (1 << j) + 1; i >= 1; i --) {
            h1[i] = min(h0[i], h0[i + m]);
        }
    }
}

inline void bit__modify(int i, int v) {
    for (; i <= L; i += i & -i) bc[i] += v;
}
inline int bit__query(int i) {
    int res = 0;
    for (; i >= 1; i -= i & -i) res += bc[i];
    return res;
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N * 2 + M; i ++) {
        al[i] = L + 1;
        for (int j = 1, l = read_int(); j <= l; j ++) {
            s[++ L] = read_int() + 100000;
        }
        ar[i] = L;
        s[++ L] = i;
    }
    get_sa();
    get_hei();
    for (int i = 1; i <= M; i ++) {
        int pos = rk[al[N * 2 + i]];
        int len = ar[N * 2 + i] - al[N * 2 + i] + 1;
        int p = pos;
        for (int j = lgL; j >= 0; j --) {
            if (p - (1 << j) + 1 >= 1 && h[j][p - (1 << j) + 1] >= len) {
                p -= 1 << j;
            }
        }
        ql[i] = p;
        p = pos;
        for (int j = lgL; j >= 0; j --) {
            if (p + (1 << j) - 1 <= L && h[j][p + 1] >= len) {
                p += 1 << j;
            }
        }
        qr[i] = p;
        qnext[i] = qlast[ql[i]], qlast[ql[i]] = i;
    }
    for (int i = 1; i <= N * 2; i ++) {
        int ii = i + 1 >> 1;
        blast[ii] = L + 1;
        for (int j = al[i]; j <= ar[i]; j ++) {
            b[rk[j]] = ii;
        }
    }
    for (int i = L; i >= 1; i --) {
        br[i] = blast[b[i]], blast[b[i]] = i;
    }
    for (int i = 1; i <= N; i ++) {
        bit__modify(blast[i], 1);
    }
    for (int i = 1; i <= L; i ++) {
        for (int j = qlast[i]; j; j = qnext[j]) {
            qans[j] = bit__query(qr[j]);
        }
        if (b[i]) {
            bit__modify(i, -1);
            bit__modify(br[i], 1);
        }
    }
    for (int i = 1; i <= M; i ++) {
        bit__modify(qr[i], 1);
    }
    for (int i = L; i >= 1; i --) {
        if (b[i]) {
            bans[b[i]] += bit__query(br[i] - 1);
            bans[b[i]] -= bit__query(i - 1);
        }
        for (int j = qlast[i]; j; j = qnext[j]) {
            bit__modify(qr[j], -1);
        }
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d\n", qans[i]);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", bans[i], i < N ? ' ' : '\n');
    }
    return 0;
}