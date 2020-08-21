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

const int MAX_N = 100000 + 5;
const int MAX_A = 1000000 + 5;

int N, A, a[MAX_N], ans[MAX_N];
bool is_prime[MAX_A];
int pn, prime[MAX_N];
int cnt[MAX_A], f[MAX_A][2];
vector<int> d[MAX_A];

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = max(A, a[i]);
        d[a[i]].push_back(1);
    }
    for (int i = 2; i <= A; i ++) {
        is_prime[i] = 1;
    }
    cnt[0] = 1e9;
    for (int i = 2; i <= A; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            cnt[i] = 1;
        }
        for (int j = 1; j <= pn && i * prime[j] <= A; j ++) {
            is_prime[i * prime[j]] = 0;
            cnt[i * prime[j]] = cnt[i] + 1;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
    for (int i = 2; i <= A; i ++) {
        for (int j = i; j <= A; j += i) {
            if (d[j].size()) {
                d[j].push_back(i);
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int x: d[a[i]]) {
            if (cnt[a[f[x][0]]] > cnt[a[i]]) {
                f[x][1] = f[x][0];
                f[x][0] = i;
            } else if (cnt[a[f[x][1]]] > cnt[a[i]]) {
                f[x][1] = i;
            }
        }
    }
    // for (int i = 1; i <= A; i ++) {
    //     printf("f[%d]=%d,%d\n", i, f[i][0], f[i][1]);
    // }
    for (int i = 1; i <= N; i ++) {
        int dis = 1e9, j = 0;
        for (int x: d[a[i]]) {
            int fx = f[x][0] != i ? f[x][0] : f[x][1];
            int dx = cnt[a[i]] + cnt[a[fx]] - cnt[x] * 2; 
            if (dis > dx || dis == dx && j > fx) {
                dis = dx, j = fx;
            }
        }
        printf("%d\n", j);
    }
    return 0;
}