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

int N, a[MAX_N];
int ai[MAX_N], al[MAX_N], ar[MAX_N];
long long ans;

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) a[i] = read_int(), ai[i] = i, al[i] = i - 1, ar[i] = i + 1;
    ar[0] = 1, al[N + 1] = N;
    sort(ai + 1, ai + 1 + N, [&] (int i, int j) { return a[i] < a[j]; });
    for (int ii = 1; ii <= N; ii ++) {
        int i = ai[ii], j1 = al[i], j2 = al[j1], k1 = ar[i], k2 = ar[k1];
        if (1 <= j2 && 1 <= j1) ans = (ans + 1ll * a[i] * a[j1] % P * a[j2] % P * (k1 - i) % P * (j2 - al[j2])) % P;
        if (1 <= j1 && k1 <= N) ans = (ans + 1ll * a[i] * a[j1] % P * a[k1] % P * (k2 - k1) % P * (j1 - j2)) % P;
        if (k1 <= N && k2 <= N) ans = (ans + 1ll * a[i] * a[k1] % P * a[k2] % P * (ar[k2] - k2) % P * (i - j1)) % P;
        ar[al[i]] = ar[i], al[ar[i]] = al[i];
    }
    printf("%lld\n", ans);
    return 0;
}