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

const int MAX_N = 500000 + 5;

int N, M;
int a[MAX_N], sp[MAX_N], sv[MAX_N], c[MAX_N];
long long ans1, ans2, ans3;
double ans0;

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int j = read_int();
        a[j] = read_int();
        sp[j] = 1;
        sv[a[j]] = 1;
    }
    for (int i = 1; i <= N; i ++) {
        sp[i] += sp[i - 1];
        sv[i] += sv[i - 1];
    }
    for (int i = 1; i <= N; i ++) {
        if (a[i]) {
            ans1 += sp[i - 1];
            for (int j = a[i]; j >= 1; j -= j & -j) {
                ans1 -= c[j];
            }
            for (int j = a[i]; j <= N; j += j & -j) {
                c[j] ++;
            }
            int pl = i - sp[i];
            int pr = N - M - pl;
            int vl = a[i] - sv[a[i]];
            int vr = N - M - vl;
            ans2 += 1ll * vr * pl;
            ans2 += 1ll * vl * pr;
        }
    }
    int n = N - M;
    ans3 = n * (n - 1ll) / 2;
    ans1 += ans2 / n;
    ans2 %= n;
    ans1 += ans3 / 2;
    ans3 %= 2;
    ans0 = 1.0 * ans2 / n + ans3 * 0.5;
    ans0 += ans1 % 10;
    ans1 /= 10;
    if (ans1) {
        printf("%lld%.8lf\n", ans1, ans0);
    } else {
        printf("%.8lf\n", ans0);
    }
    return 0;
}