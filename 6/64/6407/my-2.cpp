#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int BUFFER_SIZE = 1 << 20;
const int MAX_N = 100 + 5;
const int MAX_M = 2000 + 5;
const int P = 998244353;

char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
int N, M;
int a[MAX_N][MAX_M], A[MAX_N][MAX_M];
int f[2][MAX_N << 1];
i64 ans;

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

int main() {
    N = read_int();
    M = read_int();
    ans = 1;
    for (int i = 1; i <= N; i ++) {
        int sa = 0;
        for (int j = 1; j <= M; j ++) {
            a[i][j] = read_int();
            sa += a[i][j];
            sa -= sa >= P ? P : 0;
        }
        ans = ans * (sa + 1) % P;
        for (int j = 1; j <= M; j ++) {
            A[i][j] = sa - a[i][j];
            A[i][j] += A[i][j] < 0 ? P : 0;
        }
    }
    for (int k = 1; k <= M; k ++) {
        f[0][N] = 1;
        for (int i = 1; i <= N; i ++) {
            int Aik = A[i][k];
            int aik = a[i][k];
            int* fi = f[i & 1];
            int* fi1 = f[i & 1 ^ 1];
            for (int j = N - i; j <= N + i; j ++) {
                fi[j] = (1ll * fi1[j + 1] * Aik + 1ll * fi1[j - 1] * aik + fi1[j]) % P;
            }
        }
        i64 sf = 0;
        int* fn = f[N & 1];
        for (int j = N + 1; j <= N + N; j ++) {
            sf += fn[j];
        }
        ans -= sf % P;
        for (int i = 0; i < 2; i ++) {
            for (int j = N - N; j <= N + N; j ++) {
                f[i][j] = 0;
            }
        }
    }
    ans = (ans - 1) % P;
    ans += ans < 0 ? P : 0;
    printf("%lld\n", ans);
    return 0;
}