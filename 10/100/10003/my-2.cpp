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
    char* s0 = s, ch = read_char();
    for (; ch <= ' '; ch = read_char());
    for (; ch > ' '; ch = read_char()) {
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
char S[MAX_N], T[MAX_N];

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
Pair fl[MAX_N][MAX_M], fr[MAX_N][MAX_M];

int ql[MAX_Q], qr[MAX_Q], qi[MAX_Q], qi_[MAX_Q];
int ans[MAX_Q];

void conq_solve(int l, int r, int qil, int qir) {
    if (qil > qir || r - l + 1 < M) return;
    int mid = l + r >> 1, qnl = 0, qnr = 0, qnm = 0;
    for (int i = qil; i <= qir; i ++) {
        if (qr[qi[i]] <= mid) {
            qnl ++;
        } else if (ql[qi[i]] > mid) {
            qnr ++;
        } else {
            qnm ++;
        }
    }
    for (int i = qil, jl = qil, jm = qil + qnl, jr = qil + qnl + qnm; i <= qir; i ++) {
        if (qr[qi[i]] <= mid) {
            qi_[jl ++] = qi[i];
        } else if (ql[qi[i]] > mid) {
            qi_[jr ++] = qi[i];
        } else {
            qi_[jm ++] = qi[i];
        }
    }
    for (int i = qil; i <= qir; i ++) {
        qi[i] = qi_[i];
    }
    // printf("[l=%d,r=%d, qnm=%d,qnl=%d,qnr=%d]\n", l, r, qnm, qnl, qnr);

    if (qnm) {
        for (int k = 0; k <= M; k ++) {
            for (int j = 1; j <= k; j ++) {
                fl[mid + 1][j] = Pair(0, 0);
            }
            fl[mid + 1][k + 1] = Pair(1, 0);
            for (int i = mid; i >= l; i --) {
                fl[i][k + 1] = fl[i + 1][k + 1];
                for (int j = 1; j <= k; j ++) {
                    fl[i][j] = fl[i + 1][j];
                    if (S[i] == T[j]) {
                        fl[i][j] = fl[i][j] + fl[i + 1][j + 1] * Pair(1, a[i]);
                    }
                }
            }
            fr[mid][k] = Pair(1, 0);
            for (int j = k + 1; j <= M; j ++) {
                fr[mid][j] = Pair(0, 0);
            }
            for (int i = mid + 1; i <= r; i ++) {
                fr[i][k] = fr[i - 1][k];
                for (int j = k + 1; j <= M; j ++) {
                    fr[i][j] = fr[i - 1][j];
                    if (S[i] == T[j]) {
                        fr[i][j] = fr[i][j] + fr[i - 1][j - 1] * Pair(1, a[i]);
                    }
                }
            }
            for (int ii = qil + qnl; ii <= qir - qnr; ii ++) {
                int i = qi[ii];
                Pair t = fl[ql[i]][1] * fr[qr[i]][M];
                ans[i] += t.sum, ans[i] -= ans[i] >= P ? P : 0;
            }
        }
    }
    conq_solve(l, mid, qil, qil + qnl - 1);
    conq_solve(mid + 1, r, qir - qnr + 1, qir);
}

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    read_string(S + 1), read_string(T + 1);
    vector<int> q;
    for (int i = 1; i <= Q; i ++) {
        ql[i] = read_int(), qr[i] = read_int(), qi[i] = i;
    }
    conq_solve(1, N, 1, Q);
    int Ans = 0;
    for (int i = 1; i <= Q; i ++) {
        // printf("ans[%d]=%d\n", i, ans[i]);
        Ans ^= ans[i];
    }
    printf("%d\n", Ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}