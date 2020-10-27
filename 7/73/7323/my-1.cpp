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

typedef long long i64;

const int MAX_N = 100000 + 5;
const int MAX_A = 1000000 + 5;

int N, A, a[MAX_N];
i64 K, sa[MAX_N];
int ans, vcnt, vis[MAX_A];

char is_prime[MAX_A];
int pn, prime[MAX_A >> 3];
int min_prime[MAX_A];

void init_prime() {
    for (int i = 2; i <= A; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= A; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            min_prime[i] = i;
        }
        for (int j = 1; j <= pn && i * prime[j] <= A; j ++) {
            is_prime[i * prime[j]] = 0;
            min_prime[i * prime[j]] = prime[j];
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
}

int main() {
    N = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        sa[i] = sa[i - 1] + a[i];
        A = A < a[i] ? a[i] : A;
    }
    init_prime();
    for (int r = 1, l = 1; r <= N; r ++) {
        for (int x = a[r]; x > 1;) {
            int p = min_prime[x];
            vcnt += ++ vis[p] == 2;
            for (; x % p == 0; x /= p);
        }
        for (; vcnt; l ++) {
            for (int x = a[l]; x > 1;) {
                int p = min_prime[x];
                vcnt -= vis[p] -- == 2;
                for (; x % p == 0; x /= p);
            }
        }
        if (sa[r] - sa[l - 1] >= K && ans < r - l + 1) {
            ans = r - l + 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}