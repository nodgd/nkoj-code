#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline u64 read_int() {
    u64 x = 0;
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

const int MAX_N = 100000 + 5;
const int MAX_K = 64 + 5;

int N, K, L;
int nb, nc;
u64 A, b[MAX_K], c[MAX_K];
u64 ans1, ans2;

void calc(int s, u64 m) {
    nc = 0;
    for (int i = 0; i < nb; i ++) {
        u64 a = b[i] & m;
        for (int j = 0; j < nc; j ++) {
            a = min(a, a ^ c[j]);
        }
        if (a) c[nc ++] = a;
    }
    u64 a = 0;
    for (int j = 0; j < nc; j ++) {
        a = max(a, a ^ c[j]);
    }
    if (a == m) {
        int p = s - nc;
        if (p >= 0) ans1 += 1ull << p;
        else ans2 += 1ull << p + K;
    }
}
void dfs(int k, int s, u64 m) {
    if (k >= K) {
        return calc(s, m);
    }
    for (int i = 0; i <= L; i ++) {
        dfs(k + 1, s + i, m | 1ull << i);
    }
}
void write_ans() {
    ans1 += ans2 >> K;
    ans2 &= (1ull << K) - 1;
    printf("%llu", ans1);
    if (ans2) {
        for (; ~ans2 & 1; ans2 >>= 1, K --);
        for (int i = 0; i < K; i ++) ans2 *= 5;
        printf(".%0.*llu", K, ans2);
    }
    printf("\n");
}
int main() {
    N = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        u64 a = read_int();
        A = max(A, a);
        for (int j = 0; j < nb; j ++) {
            a = min(a, a ^ b[j]);
        }
        if (a) b[nb ++] = a;
    }
    for (L = 63; A >> L == 0; L --);
    dfs(0, 0, 0);
    write_ans();
    return 0;
}