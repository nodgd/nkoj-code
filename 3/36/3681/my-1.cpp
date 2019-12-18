#include <stdio.h>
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

const int P = 1000000007;
const int MAX_N = 2000 + 5;

char str[MAX_N];
int N;
int c[26];
int fac[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    while (b) {
        if (b & 1) {
            c = 1ll * c * a % P;
        }
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}

int main() {
    scanf("%s", str);
    N = strlen(str);
    for (int i = 0; i < N; i ++) {
        c[str[i] - 'a'] ++;
    }
    int ans = 0;
    for (int i = 0; i < 26; i ++) {
        ans += c[i] & 1;
    }
    if (ans >= 2) {
        printf("0\n");
    } else {
        N >>= 1;
        fac[0] = 1;
        for (int i = 1; i <= N; i ++) {
            fac[i] = 1ll * fac[i - 1] * i % P;
        }
        ans = 1;
        for (int i = 0; i < 26; i ++) {
            ans = 1ll * ans * fac[c[i] >> 1] % P;
        }
        ans = power_mod(ans, P - 2);
        ans = 1ll * ans * fac[N] % P;
        printf("%d\n", ans);
    }
    return 0;
}