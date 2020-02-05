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

const int MAX_N = 10 + 5;
const int MAX_S = 65536 + 5;

int N, a[MAX_N], S;
char f[MAX_S];

int gcd(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        S = gcd(a[i], S);
    }
    if (S != 1) {
        printf("0\n");
        return 0;
    }
    sort(a + 1, a + 1 + N);
    S = a[N] * a[N - 1];
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = a[i]; j <= S; j ++) {
            f[j] |= f[j - a[i]];
        }
    }
    for (; S > 0 && f[S]; S --);
    printf("%d\n", S);
    return 0;
}