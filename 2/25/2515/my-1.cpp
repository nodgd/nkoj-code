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

const int MAX_SA = 200000 + 5;

int A, B, N, V;
int s[MAX_SA];
int sa[MAX_SA], rk[MAX_SA], hei[MAX_SA];

void calcul_sa() {
    static int wc[MAX_SA], ws[MAX_SA], wr[MAX_SA];
    int v = V, *r0 = rk, *r1 = wr;
    for (int i = 1; i <= N; i ++) wc[s[i]] ++;
    for (int i = 1; i <= V; i ++) wc[i] += wc[i - 1];
    for (int i = N; i >= 1; i --) sa[wc[s[i]] --] = i;
    for (int i = 1; i <= V; i ++) wc[i] = 0;
    for (int i = !(v = 0); i <= N; i ++) rk[sa[i]] = v += s[sa[i - 1]] != s[sa[i]]; 
    for (int m = 1; m < N && v < N; m <<= 1) {
        for (int i = 1; i <= m; i ++) ws[i] = N - m + i;
        for (int i = 1, j = m + 1; i <= N;  i++) if (sa[i] > m) ws[j ++] = sa[i] - m;
        for (int i = 1; i <= N; i ++) wc[r0[i]] ++;
        for (int i = 1; i <= v; i ++) wc[i] += wc[i - 1];
        for (int i = N; i >= 1; i --) sa[wc[r0[ws[i]]] --] = ws[i];
        for (int i = 1; i <= v; i ++) wc[i] = 0;
        for (int i = !(v = 0); i <= N; i ++) r1[sa[i]] = v += r0[sa[i]] != r0[sa[i - 1]] || r0[sa[i] + m] != r0[sa[i - 1] + m];
        swap(r0, r1);
    }
    if (r0 == rk) return;
    for (int i = 1; i <= N; i ++) rk[i] = r0[i];
}
void calcul_hei() {
    for (int i = 1, k = 0; i <= N; i ++) {
        int j = sa[rk[i] - 1];
        for (k -= k > 0; s[i + k] == s[j + k]; k ++);
        hei[rk[i]] = k;
    }
}

int main() {
    int A = read_int();
    int B = read_int();
    for (int i = 1; i <= A; i ++) V = max(V, s[i] = read_int() + 2);
    for (int i = 1; i <= B; i ++) V = max(V, s[A + 1 + i] = read_int() + 2);
    s[A + 1] = 2, s[N = A + B + 2] = 1;
    calcul_sa();
    calcul_hei();
    int ans = 0, ha = 0, hb = 0;
    for (int i = 3; i <= N; i ++) {
        if (sa[i] <= A) {
            hb = min(hb, hei[i]);
            ans = max(ans, hb);
            ha = A - sa[i] + 1;
        } else {
            ha = min(ha, hei[i]);
            ans = max(ans, ha);
            hb = N - sa[i];
        }
    }
    printf("%d\n", ans);
    // printf("output:\n");
    // for (int i = !!printf("i ="); i <= N; i ++) printf("%2d%c",     i, i < N ? ' ' : '\n');
    // for (int i = !!printf("s ="); i <= N; i ++) printf("%2d%c",  s[i], i < N ? ' ' : '\n');
    // for (int i = !!printf("sa="); i <= N; i ++) printf("%2d%c", sa[i], i < N ? ' ' : '\n');
    // for (int i = !!printf("rk="); i <= N; i ++) printf("%2d%c", rk[i], i < N ? ' ' : '\n');
    // for (int i = !!printf("h ="); i <= N; i ++) printf("%2d%c",hei[i], i < N ? ' ' : '\n');
    return 0;
}