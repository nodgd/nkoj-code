#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 500000 + 5;
const int MAX_Q = 1000000 + 5;
const int MAX_S = 32 + 5;
const int BUFFER_SIZE = 1 << 20;

char _re[BUFFER_SIZE], *_rp = _re, *_rt = _re;
int T, N, Q, A, LOG;
int a[MAX_N];
i64 c[MAX_N][2], qans[MAX_Q];
int ql[MAX_Q], qr[MAX_Q], qnext[MAX_Q], qlast[MAX_N];
int sl[MAX_S], sr[MAX_S], sv[MAX_S], S;

inline char read_char() {
    return *(_rp == _rt ? _rt = _re + fread(_re, 1, BUFFER_SIZE, stdin), _rp = _re: _rp) ++;
}

inline int read_int() {
    char ch = read_char();
    int x = 0;
    while (ch < '0' || ch > '9') {
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return x;
}

void segment_push(int i, int ai) {
    int S_ = 0;
    for (int j = 1; j <= S; j ++) {
        sv[j] &= ai;
        if (S_ != 0 && sv[j] == sv[S_]) {
            sr[S_] = sr[j];
        } else {
            S_ ++;
            sl[S_] = sl[j];
            sr[S_] = sr[j];
            sv[S_] = sv[j];
        }
    }
    if (sv[S_] == ai) {
        sr[S_] = i;
    } else {
        S_ ++;
        sl[S_] = i;
        sr[S_] = i;
        sv[S_] = ai;
    }
    S = S_;
}

void segment_add(int l, int r, int v) {
    int v1 = v * l;
    for (int j = l; j <= N; j += j & -j) {
        c[j][0] += v;
        c[j][1] += v1;
    }
    v1 = v * (r + 1);
    for (int j = r + 1; j <= N; j += j & -j) {
        c[j][0] -= v;
        c[j][1] -= v1;
    }
}

i64 segment_query(int l, int r) {
    i64 res = 0, s0 = 0, s1 = 0;
    for (int j = r; j >= 1; j -= j & -j) {
        s0 += c[j][0];
        s1 += c[j][1];
    }
    res += (r + 1) * s0 - s1;
    s0 = s1 = 0;
    for (int j = l - 1; j >= 1; j -= j & -j) {
        s0 += c[j][0];
        s1 += c[j][1];
    }
    res -= l * s0 - s1;
    return res;
}

int main() {
    int clo = 0;
    T = read_int();
    while (T --) {
        N = read_int();
        Q = read_int();
        for (int i = 1; i <= N; i ++) {
            a[i] = read_int();
            qlast[i] = 0;
            c[i][0] = 0;
            c[i][1] = 0;
        }
        for (int i = 1; i <= Q; i ++) {
            qans[i] = 0;
            ql[i] = read_int();
            qr[i] = read_int();
            qnext[i] = qlast[qr[i]];
            qlast[qr[i]] = i;
        }
        S = 0;
        clo -= clock();
        for (int i = 1; i <= N; i ++) {
            segment_push(i, a[i]);
            for (int j = 1; j <= S; j ++) {
                int t = sqrt(sv[j]) + 0.1;
                if (t * t == sv[j]) {
                    segment_add(sl[j], sr[j], 1);
                }
            }
            for (int j = qlast[i]; j; j = qnext[j]) {
                qans[j] = segment_query(ql[j], qr[j]);
            }
        }
        clo += clock();
        for (int i = 1; i <= Q; i ++) {
            printf("%lld\n", qans[i]);
        }
    }
    fprintf(stderr, "%d %d\n", clock(), clo);
    return 0;
}