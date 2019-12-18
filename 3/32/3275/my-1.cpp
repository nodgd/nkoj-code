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

const int MAX_N = 40000 + 5;
const int Bs = 300;
const int MAX_Bn = MAX_N / Bs + 5;

int N, M, Bn, last_ans;
int a[MAX_N];
int bc[MAX_Bn][MAX_N], tc[MAX_N];
int blans[MAX_Bn][MAX_Bn], brans[MAX_Bn][MAX_Bn];

void block_init() {
    Bn = (N - 1) / Bs + 1;
    for (int br = 0; br < Bn; br ++) {
        int *c = bc[br];
        int res = 0;
        for (int bl = br; bl >= 0; bl --) {
            int l = bl * Bs + 1;
            int r = min((bl + 1) * Bs, N);
            for (int i = r; i >= l; i --) {
                for (int j = a[i] - 1; j >= 1; j -= j & -j) {
                    res += c[j];
                }
                for (int j = a[i]; j <= N; j += j & -j) {
                    c[j] ++;
                }
            }
            blans[bl][br] += res;
            if (br + 1 < Bn) {
                blans[bl][br + 1] -= res;
            }
        }
    }
}

void block_modify(int l, int r) {
    int bl = (l - 2 + Bs) / Bs;
    int br = r / Bs - 1;
    int res = 0;
    int x = a[l];
    for (int i = bl * Bs + 1; i < l; i ++) {
        res += a[i] > x;
    }
    blans[bl][bl] -= res;
    for (int b = bl - 1; b >= 0; b --) {
        res += min((b + 1) * Bs, N) - b * Bs;
        const int *rc = bc[b];
        const int *lc = b ? bc[b - 1] : bc[Bn];
        for (int j = x; j >= 1; j -= j & -j) {
            res -= rc[j] - lc[j];
        }
        blans[b][bl] -= res;
    }
    x = a[l];
}

int block_query(int l, int r) {
    int bl = (l - 2 + Bs) / Bs;
    int br = r / Bs - 1;
    int L = bl * Bs + 1;
    int R = (br + 1) * Bs;
    int res = 0;
    if (bl > br) {
        for (int i = r; i >= l; i --) {
            for (int j = a[i] - 1; j >= 1; j -= j & -j) {
                res += tc[j];
            }
            for (int j = a[i]; j <= N; j += j & -j) {
                tc[j] ++;
            }
        }
        for (int i = l; i <= r; i ++) {
            for (int j = a[i]; j <= N; j += j & -j) {
                tc[j] = 0;
            }
        }
    } else {
        for (int b = bl; b <= br; b ++) {
            res += blans[bl][b];
        }
        for (int b = br; b >= bl; j --) {
            res += brans[b][br];
        }
        const int *lc = bl ? bc[bl - 1] : bc[Bn];
        const int *rc = bc[br];
        for (int i = L - 1; i >= l; i --) {
            for (int j = a[i] - 1; j >= 1; j -= j & -j) {
                res += tc[j] + rc[j] - lc[j];
            }
            for (int j = a[i]; j <= N; j += j & -j) {
                tc[j] ++;
            }
        }
        for (int i = R + 1; i <= r; i ++) {
            res += i - l;
            for (int j = a[i]; j >= 1; j -= j & -j) {
                res -= tc[j] + rc[j] - lc[j];
            }
            for (int j = a[i]; j <= N; j += j & -j) {
                tc[j] ++;
            }
        }
        for (int i = l; i < L; i ++) {
            for (int j = a[i]; j <= N; j += j & -j) {
                tc[j] = 0;
            }
        }
        for (int i = r; i > R; i --) {
            for (int j = a[i]; j <= N; j += j & -j) {
                tc[j] = 0;
            }
        }
    }
    return res;
}

int main() {
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    block_init();
    for (int i = 1; i <= M; i ++) {
        int op = read_int()
        int l = read_int();
        int r = read_int();
        l = (l + last_ans) % N + 1;
        r = (r + last_ans) % N + 1;
        if (l > r) {
            swap(l, r);
        }
        if (op == 1) {
            block_modify(l, r);
        } else {
            int res = block_query(l, r);
            printf("%d\n", res);
        }
    }
    return 0;
}