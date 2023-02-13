#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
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

const int MAX_N = 300000 + 5;

int M, N, N2;
i64 opt[MAX_N][3], pos[MAX_N], bs[MAX_N];

inline int get_pos(int i) {
    return lower_bound(pos + 1, pos + 1 + N, i) - pos;
}
inline void bit__modify(int i, i64 t) {
    for (; i >= 1; i -= i & -i) bs[i] += t;
}
inline int bit__suffix(i64 s) {
    int i = 0;
    for (int j = N2; j >= 1; j >>= 1) {
        i + j <= N && bs[i + j] >= s ? i += j : s -= bs[i + j];
    }
    return i;
}
inline i64 bit__sum(int i) {
    i64 s = 0;
    for (; i <= N; i += i & -i) s += bs[i];
    return s;
}
inline void bit__query(i64 row, i64 k, i64 &dir, i64 &x, i64 &y) {
    i64 i = 0, s = 0, t;
    for (int j = N2; j >= 1; j >>= 1) {
        if (i + j <= N && pos[i + j] <= row && row - pos[i + j] + bs[i + j] + s > k) {
            i += j;
        } else {
            // printf("        i=%lld,j=%d,s+=%lld,s=%lld\n", i, j, bs[i + j], s);
            s += bs[i + j];
        }
    }
    // printf("      bs=");
    // for (int j = 1; j <= N; j ++) {
    //     printf("%lld,", bs[j]);
    // }
    // printf("\n");
    // printf("      bit__query: row=%lld,k=%lld, i=%lld,pos[i]=%lld,bs=%lld,s=%lld, t=%lld\n", 
    //     row, k, i, pos[i], bs[i], s, t
    // );
    if (k < (t = row - pos[i] + s)) {
        dir = 'D', x = pos[i] + t - k, y = s;
    } else {
        dir = 'L', x = pos[i], y = s + 1 + k - t;
    }
}

int main() {
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        i64 &o = opt[i][0];
        for (; o <= ' '; o = read_char());
        opt[i][1] = read_int() - (o == '-');
        if (o == '+' || o == '-') {
            opt[i][2] = read_int();
            pos[++ N] = opt[i][1];
        }
    }
    sort(pos + 1, pos + 1 + N);
    N = unique(pos + 1, pos + 1 + N) - pos - 1;
    for (N2 = 1; N2 << 1 <= N; N2 <<= 1);


    // printf("N=%d, pos=\n", N);
    // for (int i = 1; i <= N; i ++) {
    //     printf("%lld,", pos[i]);
    // }
    // printf("\n");

    for (int i = 1; i <= M; i ++) {
        char o = opt[i][0];
        if (o == '+') {
            bit__modify(get_pos(opt[i][1]), opt[i][2]);
        } else if (o == '-') {
            i64 s = 0, t = 0, j = 0;
            for (; s < opt[i][2]; s += t) {
                if (pos[j = bit__suffix(1)] <= opt[i][1]) break;
                t = min(bs[j], (i64)opt[i][2] - s);
                bit__modify(j, -t);
            }
            bit__modify(get_pos(opt[i][1]), s);
        } else if (o == 'R') {
            for (int j = i - 1; j >= i - opt[i][1]; j --) {
                if (opt[j][0] == '+') {
                    bit__modify(get_pos(opt[j][1]), -opt[j][2]);
                }
            }
        } else {
            i64 row = pos[bit__suffix(1)], p, q, l, r, m, d, x, y, x_;
            if (!row) {
                printf("-1 -1\n");
            } else {
                for (p = row + bit__sum(1) - 1, q = opt[i][1], l = 0, r = p / q; l < r; ) {
                    m = l + r >> 1;
                    bit__query(row, q * m, d, x, y);
                    d == 'D' ? r = m : l = m + 1;
                    // printf("    row=%lld,col=%lld  p=%lld,q=%lld, m=%lld,d='%c',x=%lld,y=%lld\n", 
                    //     row, p + 1 - row, p, q, m, (char)d, x, y
                    // );
                }
                bit__query(row, q * l, d, x, y);
                bit__query(row, q * (l - 1), d, x_, y);
                printf("%lld %lld\n", x, y);
            }
        }
    }
    return 0;
}