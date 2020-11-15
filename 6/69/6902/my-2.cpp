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
const int P = 1000000007;

int N, ans, a[MAX_N], ai[MAX_N], aj[MAX_N], c[1 << 15 | 5], al[MAX_N], ar[MAX_N];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) a[i] = read_int(), al[i] = i - 1, ar[i] = i + 1;
    ar[0] = 1, al[N + 1] = N;
    for (int i = 1; i <= N; i ++) c[a[i] & 32767] ++;
    for (int i = 1; i <= 32767; i ++) c[i] += c[i - 1];
    for (int i = N; i >= 1; i --) aj[c[a[i] & 32767] --] = i;
    for (int i = 0; i <= 32767; i ++) c[i] = 0;
    for (int i = 1; i <= N; i ++) c[a[i] >> 15] ++;
    for (int i = 1; i <= 32767; i ++) c[i] += c[i - 1];
    for (int i = N; i >= 1; i --) ai[c[a[aj[i]] >> 15] --] = aj[i];
    sort(ai + 1, ai + 1 + N, [&] (int i, int j) { return a[i] < a[j]; });
    for (int ii = 1; ii <= N; ii ++) {
        int i = ai[ii], j1 = al[i], j2 = al[j1], k1 = ar[i], k2 = ar[k1];
        long long res = 0;
        if (1 <= j2 && 1 <= j1) res += 1ll * a[j1] * a[j2] % P * (k1 - i) % P * (j2 - al[j2]);
        if (1 <= j1 && k1 <= N) res += 1ll * a[j1] * a[k1] % P * (k2 - k1) % P * (j1 - j2);
        if (k1 <= N && k2 <= N) res += 1ll * a[k1] * a[k2] % P * (ar[k2] - k2) % P * (i - j1);
        ans = (ans + res % P * a[i]) % P;
        ar[al[i]] = ar[i], al[ar[i]] = al[i];
    }
    printf("%d\n", ans);
    return 0;
}