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

const int MAX_N = 200000 + 5;

int N, A, a[MAX_N];
int pn, prime[MAX_N / 10], min_prime[MAX_N];
char is_prime[MAX_N];
vector<int> pv[MAX_N];
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int f[MAX_N], ans;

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

void dp(int u, int fa, int p) {
    f[u] = 1;
    a[u] = 0;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (a[v] == p) {
            dp(v, u, p);
            ans = max(ans, f[u] + f[v]);
            f[u] = max(f[u], f[v] + 1);
        }
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = max(A, a[i]);
    }
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    init_prime();
    for (int i = 1; i <= N; i ++) {
        for (int x = a[i]; x > 1; ) {
            int p = min_prime[x];
            pv[p].push_back(i);
            do {
                x /= p;
            } while (x % p == 0);
        }
        a[i] = 0;
    }
    for (int i = 1; i <= pn; i ++) {
        int p = prime[i];
        if (pv[p].size() <= ans) {
            continue;
        }
        for (int v: pv[p]) {
            a[v] = p;
        }
        for (int v: pv[p]) {
            if (a[v] == p) {
                dp(v, 0, p);
                ans = max(ans, f[v]);
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}