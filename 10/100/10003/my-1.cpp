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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 200000 + 5;
const int MAX_M = 30 + 2;
const int MAX_Q = 1000000 + 5;
const int P = 1000000007;

int N, M, Q;
int a[MAX_N];
char S[MAX_N], T[MAX_M];

struct Pair {
    int cnt, sum;
    Pair() : cnt(0), sum(0) {}
    Pair(int cnt_, int sum_) : cnt(cnt_), sum(sum_) {}
};
inline Pair operator + (const Pair &a, const Pair &b) {
    Pair c;
    c.cnt = a.cnt + b.cnt;
    c.cnt -= c.cnt >= P ? P : 0;
    c.sum = a.sum + b.sum;
    c.sum -= c.sum >= P ? P : 0;
    return c;
}
inline Pair operator * (const Pair &a, const Pair &b) {
    Pair c;
    c.cnt = 1ll * a.cnt * b.cnt % P;
    c.sum = (1ll * a.cnt * b.sum + 1ll * a.sum * b.cnt) % P;
    return c;
}
Pair f[MAX_N][MAX_M];
int ans[MAX_Q];

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    read_string(S + 1), read_string(T + 1);
    for (int qid = 1; qid <= Q; qid ++) {
        int l = read_int(), r = read_int();
        f[l - 1][0] = Pair(1, 0);
        for (int j = 1; j <= M; j ++) {
            f[l - 1][j] = Pair(0, 0);
        }
        for (int i = l; i <= r; i ++) {
            f[i][0] = f[i - 1][0];
            for (int j = 1; j <= M; j ++) {
                f[i][j] = f[i - 1][j];
                if (S[i] == T[j]) {
                    f[i][j] = f[i][j] + f[i - 1][j - 1] * Pair(1, a[i]);
                }
            }
        }
        ans[qid] = f[r][M].sum;
    }
    int Ans = 0;
    for (int i = 1; i <= Q; i ++) {
        printf("ans[%d]=%d\n", i, ans[i]);
        Ans ^= ans[i];
    }
    printf("%d\n", Ans);
    return 0;
}