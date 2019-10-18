#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1000000 + 5;
int N, Q;
i64 a[MAX_N][2], b[MAX_N][2];

static char _R_read_buf[32 << 20];
char* _R_read_ptr = _R_read_buf;
char* _R_read_end = _R_read_buf;
inline char read_char() {
    if (_R_read_ptr == _R_read_end) {
        _R_read_end = _R_read_buf + fread(_R_read_buf, 1, 1 << 20, stdin);
        _R_read_ptr = _R_read_buf;
    }
    return *_R_read_ptr ++;
}
inline int read_int() {
    int x = 0;
    bool flag = false;
    char ch = read_char();
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = true;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

int main() {
    N = read_int();
    Q = read_int();
    for (register int i = 1, aa = 0; i <= N; i ++) {
        a[i][0] = read_int();
        a[i][1] = a[i - 1][1] + (a[i][0] - a[i - 1][0]) * i;
        b[i][0] = a[i][0] - a[i ^ i & -i][0];
        b[i][1] = a[i][1] - a[i ^ i & -i][1];
    }
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        if (op == 1) {
            register i64 x = read_int();
            register i64 xl = x * l;
            register i64 xr = x * (r + 1);
            for (register int j = l; j <= N; j += j & -j) {
                b[j][0] += x;
                b[j][1] += xl;
            }
            for (register int j = r + 1; j <= N; j += j & -j) {
                b[j][0] -= x;
                b[j][1] -= xr;
            }
        } else {
            i64 ans = 0;
            register i64 res0 = 0;
            register i64 res1 = 0;
            for (register int j = r; j >= 1; j -= j & -j) {
                res0 += b[j][0];
                res1 += b[j][1];
            }
            ans += res0 * (r + 1) - res1;
            res0 = 0;
            res1 = 0;
            for (register int j = l - 1; j >= 1; j -= j & -j) {
                res0 += b[j][0];
                res1 += b[j][1];
            }
            ans -= res0 * l - res1;
            printf("%lld\n", ans);
        }
    }
    return 0;
}