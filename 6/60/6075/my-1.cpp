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
const int P = 1000000007;
const int n = 1e6;

char is_prime[MAX_A];
int pn, prime[MAX_A >> 3];
int minp[MAX_A];

int T, N, ans;
int a[MAX_N], fath[MAX_N], plast[MAX_A];

void init_prime() {
    for (int i = 2; i <= n; i ++) {
        is_prime[i] = 1;
    }
    for (int i = 2; i <= n; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            minp[i] = i;
        }
        for (int j = 1; j <= pn && i * prime[j] <= n; j ++) {
            is_prime[i * prime[j]] = 0;
            minp[i * prime[j]] = prime[j];
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
}

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
void merge(int i, int j) {
    fath[get_fath(i)] = get_fath(j);
}

int main() {
    init_prime();
    T = read_int();
    while (T --) {
        N = read_int();
        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
            a[i] = read_int();
            for (int x = a[i]; x > 1; ) {
                int p = minp[x];
                if (plast[p]) {
                    merge(plast[p], i);
                }
                plast[p] = i;
                do x /= p;
                while (x % p == 0);
            }
        }
        ans = 1;
        for (int i = 1; i <= N; i ++) {
            if (fath[i] == i) {
                ans <<= 1, ans -= ans >= P ? P : 0;
            }
        }
        ans -= 2, ans += ans < 0 ? P : 0;
        printf("%d\n", ans);

        for (int i = 1; i <= n; i ++) {
            plast[i] = 0;
        }
    }
    return 0;
}