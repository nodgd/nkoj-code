#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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
inline i64 read_int64() {
    i64 x = 0;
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

typedef double f64;

const int MAX_N = 80 + 5;
const int MAX_M = 320 + 5;

int N, M;
int ax[MAX_N], ay[MAX_N];
int ck[MAX_M], ca[MAX_M], cb[MAX_M], cc[MAX_M];
int ap[MAX_N], apt[MAX_N];
i64 az[MAX_N], best_ans;

bool cmp_by_az(int i, int j) {
    return az[i] > az[j];
}

i64 dp(const int p[]) {
    i64 res = 0;
    for (int i = 1; i <= M; i ++) {
        cc[i] = cb[i];
    }
    for (int ii = 1; ii <= N; ii ++) {
        int i = p[ii];
        bool ok = true;
        for (int j = 1; j <= M; j ++) {
            if (ck[j] == 0 && ax[i] >= ca[j] && !cc[j] ||
                ck[j] == 1 && ay[i] >= ca[j] && !cc[j] ||
                ck[j] == 2 && ax[i] <= ca[j] && !cc[j] ||
                ck[j] == 3 && ay[i] <= ca[j] && !cc[j]
                ) {
                ok = false;
            }
        }
        if (ok) {
            res += az[i];
            for (int j = 1; j <= M; j ++) {
                if (ck[j] == 0 && ax[i] >= ca[j] ||
                    ck[j] == 1 && ay[i] >= ca[j] ||
                    ck[j] == 2 && ax[i] <= ca[j] ||
                    ck[j] == 3 && ay[i] <= ca[j]
                    ) {
                    cc[j] --;
                }
            }
        }
    }
    return res;
}

void solve() {
    for (int i = 1; i <= N; i ++) {
        int j = rand() % i + 1;
        ap[i] = ap[j];
        ap[j] = i;
    }
    i64 ans = dp(ap);
    for (f64 T = 10000; T > 1e-6; T *= 0.981) {
        for (int i = 1; i <= N; i ++) {
            apt[i] = ap[i];
        }
        for (int i = 1; i <= 5; i ++) {
            int i1 = rand() % N + 1;
            int i2 = rand() % N + 1;
            swap(apt[i1], apt[i2]);
        }
        i64 res = dp(apt);
        if (res >= ans || exp((ans - res) / T) * RAND_MAX > rand()) {
            ans = ans < res ? res : ans;
            for (int i = 1; i <= N; i ++) {
                apt[i] = ap[i];
            }
        }
    }
    best_ans = best_ans < ans ? ans : best_ans;
}

int main() {
    srand(12345);
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        ax[i] = read_int();
        ay[i] = read_int();
        az[i] = read_int64();
    }
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        char op = read_char();
        while (op < 'A') {
            op = read_char();
        }
        ck[i] = op == 'R' ? 0 : op == 'U' ? 1 : op == 'L' ? 2 : 3;
        ca[i] = read_int();
        cb[i] = read_int();
    }
    int r = 0;
    while (1) {
        int st_time = clock();
        solve();
        r ++;
        int en_time = clock();
        if (en_time * 2 - st_time > 990) {
            break;
        }
    }
    printf("%lld\n", best_ans);
    fprintf(stderr, "solve_r = %d clock=%d\n", r, clock());
    return 0;
}