#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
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
inline void write_int(register int x) {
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

const int MAX_SA = 1000000 + 5;

int N, V;
char s[MAX_SA];
int sa[MAX_SA], rk[MAX_SA], hei[MAX_SA];

void calcul_sa() {
    static int wc[MAX_SA], ws[MAX_SA], wr[MAX_SA];
    int v = V, *r0 = rk, *r1 = wr;
    for (register int i = 1; i <= N; i ++) wc[s[i]] ++;
    for (register int i = 1; i <= V; i ++) wc[i] += wc[i - 1];
    for (register int i = N; i >= 1; i --) sa[wc[s[i]] --] = i;
    for (register int i = 1; i <= V; i ++) wc[i] = 0;
    for (register int i = !(v = 0); i <= N; i ++) rk[sa[i]] = v += s[sa[i - 1]] != s[sa[i]]; 
    for (register int m = 1; m < N && v < N; m <<= 1) {
        for (register int i = 1; i <= m; i ++) ws[i] = N - m + i;
        for (register int i = 1, j = m + 1; i <= N;  i++) if (sa[i] > m) ws[j ++] = sa[i] - m;
        for (register int i = 1; i <= N; i ++) wc[r0[i]] ++;
        for (register int i = 1; i <= v; i ++) wc[i] += wc[i - 1];
        for (register int i = N; i >= 1; i --) sa[wc[r0[ws[i]]] --] = ws[i];
        for (register int i = 1; i <= v; i ++) wc[i] = 0;
        for (register int i = !(v = 0); i <= N; i ++) r1[sa[i]] = v += r0[sa[i]] != r0[sa[i - 1]] || r0[sa[i] + m] != r0[sa[i - 1] + m];
        swap(r0, r1);
    }
    if (r0 == rk) return;
    for (register int i = 1; i <= N; i ++) rk[i] = r0[i];
}
void calcul_hei() {
    for (register int i = 1, k = 0; i <= N; i ++) {
        int j = sa[rk[i] - 1];
        for (k -= k > 0; s[i + k] == s[j + k]; k ++);
        hei[rk[i]] = k;
    }
}

int main() {
    scanf("%s", s + 1);
    N = strlen(s + 1), V = 'z';
    calcul_sa();
    calcul_hei();
    for (register int i = 1; i <= N; i ++) write_int(sa[i]), write_char(i < N ? ' ' : '\n');
    for (register int i = 2; i <= N; i ++) write_int(hei[i]), write_char(i < N ? ' ' : '\n');
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}