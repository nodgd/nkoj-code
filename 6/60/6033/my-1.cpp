#include <bits/stdc++.h>

int main() {
    using namespace std;

    typedef char i8;
    typedef unsigned char u8;
    typedef short i16;
    typedef unsigned short u16;
    typedef int i32;
    typedef unsigned int u32;
    typedef long long i64;
    typedef unsigned long long u64;
    #ifdef __int128_t
        typedef __int128_t i128;
        typedef __uint128_t u128;
    #endif
    typedef float f32;
    typedef double f64;

    static char _R_read_buf[1 << 20];
    char* _R_read_ptr = _R_read_buf;
    char* _R_read_end = _R_read_buf;
    bool _R_read_eof = false;
    auto read_char = [&] () {
        if (_R_read_eof) {
            return '\0';
        }
        if (_R_read_ptr == _R_read_end) {
            _R_read_end = _R_read_buf + fread(_R_read_buf, 1, 1 << 20, stdin);
            _R_read_ptr = _R_read_buf;
        }
        if (_R_read_end == _R_read_buf) {
            _R_read_eof = true;
            return '\0';
        }
        return *_R_read_ptr ++;
    };
    auto read_eof = [&] () {
        char ch = read_char();
        while (!_R_read_end && ch <= ' ') {
            ch = read_char();
        }
        _R_read_ptr -= !_R_read_eof;
        return _R_read_eof;
    };
    auto read_visible_char = [&] () {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        return ch;
    };
    auto read_string = [&] (char* s, bool accept_space = false) {
        char ch = read_char();
        while (!_R_read_eof && (ch < ' ' || (ch == ' '  && !accept_space))) {
            ch = read_char();
        }
        if (_R_read_eof) {
            return;
        }
        while (ch > ' ' || (accept_space && ch == ' ')) {
            *s++ = ch;
            ch = read_char();
        }
        *s = 0;
    };
    auto read_int = [&] () {
        int x = 0;
        bool flag = false;
        char ch = read_char();
        while (!_R_read_eof && ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
        }
        if (_R_read_eof) {
            return 0;
        }
        if (ch == '-') {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };
    auto read_int64 = [&] () {
        i64 x = 0;
        bool flag = false;
        char ch = read_char();
        while (!_R_read_eof && ch != '-' && (ch < '0' || ch > '9')) {
            ch = read_char();
        }
        if (_R_read_eof) {
            return 0ll;
        }
        if (ch == '-') {
            flag = true;
            ch = read_char();
        }
        for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
            x = x * 10 + (ch - '0');
        }
        return flag ? -x : x;
    };

    const int MAX_N = 100 + 5;
    const i64 INF = 999999999999999999ll;
    int N, M, x0, y0, T;
    static int a[MAX_N][MAX_N];
    static i64 b[MAX_N][MAX_N], f[2][MAX_N][MAX_N];
    static int dx[] = {0, -1, 0, 1}, dy[] = {1, 0, -1, 0};
    i64 ans = -INF;
    N = read_int();
    M = read_int();
    x0 = read_int();
    y0 = read_int();
    T = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = read_int();
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            i64 t = -INF;
            for (int k = 0; k < 4; k ++) {
                int nx = i + dx[k];
                int ny = j + dy[k];
                if (1 <= nx && nx <= N && 1 <= ny && ny <= M && t < a[nx][ny]) {
                    t = a[nx][ny];
                }
            }
            b[i][j] = t + a[i][j];
        }
    }
    for (int x = 0; x <= N + 1; x ++) {
        for (int y = 0; y <= M + 1; y ++) {
            f[0][x][y] = -INF;
            f[1][x][y] = -INF;
        }
    }
    f[0][x0][y0] = a[x0][y0];
    ans = b[x0][y0] * (T >> 1);
    int T_ = min(T >> 1, (N + 1) * (M + 1) >> 1);
    for (int t = 1; t <= T_; t ++) {
        auto f0 = f[t & 1];
        auto f1 = f[t & 1 ^ 1];
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= M; y ++) {
                i64 tmp = -INF;
                for (int k = 0; k < 4; k ++) {
                    int nx = x + dx[k];
                    int ny = y + dy[k];
                    if (tmp < f1[nx][ny]) {
                        tmp = f1[nx][ny];
                    }
                }
                if (tmp >= 0) {
                    f0[x][y] = tmp + a[x][y];
                    tmp = (f0[x][y] << 1) + b[x][y] * (T - t - t >> 1) - a[x][y];
                    ans = ans < tmp ? tmp : ans;
                } else {
                    f0[x][y] = -INF;
                }
            }
        }
    }
    printf("%lld\n", ans);
    return 0;
}