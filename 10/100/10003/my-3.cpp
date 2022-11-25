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
vector<int> pos_inc[26], pos_dec[26];

struct Pair {
    int cnt, sum;
} f[MAX_M], g[MAX_Q];

int ql[MAX_Q], qr[MAX_Q];
int qid_l[MAX_Q], qid_r[MAX_Q], qid_[MAX_Q];
int Ans, ans[MAX_Q];

void conq_solve(int l, int r, int qil, int qir) {
    if (qil > qir || r - l + 1 < M) return;
    int mid = l + r >> 1, qnl = 0, qnr = 0, qnm = 0;
    for (int ii = qil, i; ii <= qir; ii ++) i = qid_l[ii], (qr[i] <= mid ? qnl : ql[i] > mid ? qnr : qnm) ++;
    for (int ii = qil, i, jl = qil, jm = qil + qnl, jr = qil + qnl + qnm; ii <= qir; ii ++) {
        i = qid_l[ii], qid_[(qr[i] <= mid ? jl : ql[i] > mid ? jr : jm) ++] = i;
    }
    for (int ii = qil; ii <= qir; ii ++) qid_l[ii] = qid_[ii];
    for (int ii = qil, i, jl = qil, jm = qil + qnl, jr = qil + qnl + qnm; ii <= qir; ii ++) {
        i = qid_r[ii], qid_[(qr[i] <= mid ? jl : ql[i] > mid ? jr : jm) ++] = i;
    }
    for (int ii = qil; ii <= qir; ii ++) qid_r[ii] = qid_[ii];
    
    int qml = qil + qnl, qmr = qir - qnr;
    for (int k = 0; k <= M && qnm; k ++) {
        for (int j = 1; j <= k; j ++) f[j].cnt = f[j].sum = 0;
        f[k + 1].cnt = 1, f[k + 1].sum = 0;
        for (int p = mid, ii = qmr, i; p >= l && ii >= qml; p --) {
            for (int j: pos_inc[S[p]]) {
                if (j <= k) {
                    f[j].sum = (f[j].sum + f[j + 1].sum + 1ll * f[j + 1].cnt * a[p]) % P;
                    f[j].cnt += f[j + 1].cnt, f[j].cnt -= f[j].cnt >= P ? P : 0;
                }
            }
            for (; ii >= qml && ql[i = qid_l[ii]] == p; ii --) {
                g[i] = f[1];
            }
        }
        for (int j = k + 1; j <= M; j ++) f[j].cnt = f[j].sum = 0;
        f[k].cnt = 1, f[k].sum = 0;
        for (int p = mid + 1, ii = qml, i; p <= r && ii <= qmr; p ++) {
            for (int j: pos_dec[S[p]]) {
                if (j > k) {
                    f[j].sum = (f[j].sum + f[j - 1].sum + 1ll * f[j - 1].cnt * a[p]) % P;
                    f[j].cnt += f[j - 1].cnt, f[j].cnt -= f[j].cnt >= P ? P : 0;
                }
            }
            for (; ii <= qmr && qr[i = qid_r[ii]] == p; ii ++) {
                ans[i] = (ans[i] + 1ll * g[i].cnt * f[M].sum + 1ll * g[i].sum * f[M].cnt) % P;
            }
        }
    }
    conq_solve(l, mid, qil, qml - 1), conq_solve(mid + 1, r, qmr + 1, qir);
}

int main() {
    N = read_int(), M = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) a[i] = read_int();
    read_string(S + 1), read_string(T + 1);
    for (int i = 1; i <= N; i ++) S[i] -= 'a';
    for (int i = 1; i <= M; i ++) T[i] -= 'a';
    for (int i = 1; i <= M; i ++) pos_inc[T[i]].push_back(i);
    for (int i = M; i >= 1; i --) pos_dec[T[i]].push_back(i);
    for (int i = 1; i <= Q; i ++) ql[i] = read_int(), qr[i] = read_int();
    for (int i = 1; i <= Q; i ++) qid_l[i] = qid_r[i] = i;
    sort(qid_l + 1, qid_l + 1 + Q, [] (int i, int j) { return ql[i] < ql[j]; });
    sort(qid_r + 1, qid_r + 1 + Q, [] (int i, int j) { return qr[i] < qr[j]; });
    conq_solve(1, N, 1, Q);
    for (int i = 1; i <= Q; i ++) Ans ^= ans[i];
    printf("%d\n", Ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}