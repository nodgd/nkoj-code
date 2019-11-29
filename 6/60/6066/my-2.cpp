#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 500000 + 5;
const int MAX_Q = 1000000 + 5;
const int MAX_S = 32 + 5;
const int BUFFER_SIZE = 1 << 20;

char _re[BUFFER_SIZE], *_rp = _re, *_rt = _re;
char _wr[BUFFER_SIZE], *_wp = _wr;
int T, N, Q;
int a[MAX_N], si[MAX_S], sa[MAX_S], S;
i64 c[MAX_N][2], qans[MAX_Q];
int ql[MAX_Q], qr[MAX_Q], qnext[MAX_Q], qlast[MAX_N];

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

inline char*& write_flush() {
    fwrite(_wr, 1, _wp - _wr, stdout);
    return _wp = _wr;
}

inline void write_char(char ch) {
    *(_wp - _wr - BUFFER_SIZE ? _wp : write_flush()) ++ = ch;
}

inline void write_int64(i64 x) {
    if (x == 0) {
        write_char('0');
    } else {
        static char tmp[30];
        int i = 0;
        for (; x; x /= 10) {
            tmp[i ++] = x % 10 + '0';
        }
        for (i --; i >= 0; i --) {
            write_char(tmp[i]);
        }
    }
}

void segment_push(int i, int ai) {
    si[++ S] = i;
    sa[S] = ai;
    int S_ = 0;
    for (int j = 1; j <= S; j ++) {
        sa[j] &= ai;
        if (S_ != 0 && sa[j] == sa[S_]) {
            si[S_] = si[j];
        } else {
            S_ ++;
            si[S_] = si[j];
            sa[S_] = sa[j];
        }
    }
    S = S_;
}

void segment_add(int l, int v) {
    int v1 = v * l;
    for (int j = l; j <= N; j += j & -j) {
        c[j][0] += v;
        c[j][1] += v1;
    }
}

i64 segment_query(int r) {
    i64 res = 0, s0 = 0, s1 = 0;
    for (int j = r; j >= 1; j -= j & -j) {
        s0 += c[j][0];
        s1 += c[j][1];
    }
    res += (r + 1) * s0 - s1;
    return res;
}

int main() {
    freopen("c.in", "r", stdin);
    freopen("c.out", "w", stdout);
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
            qnext[i] = qlast[ql[i]];
            qlast[ql[i]] = i;
        }
        si[S = 0] = N + 1;
        for (int i = N; i >= 1; i --) {
            segment_push(i, a[i]);
            for (int j = S, f = 0; j >= 1; j --) {
                int t = sqrt(sa[j]) + 0.1;
                int ff = t * t == sa[j];
                if (ff != f) {
                    segment_add(si[j], ff - f);
                    f = ff;
                }
            }
            for (int j = qlast[i]; j; j = qnext[j]) {
                qans[j] = segment_query(qr[j]);
            }
        }
        for (int i = 1; i <= Q; i ++) {
            write_int64(qans[i]);
            write_char('\n');
        }
    }
    write_flush();
    return 0;
}