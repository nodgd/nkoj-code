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
    static char* _R_read_ptr = _R_read_buf;
    static char* _R_read_end = _R_read_buf;
    static bool _R_read_eof = false;
    static auto read_char = [&] () {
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
    static auto read_eof = [&] () {
        char ch = read_char();
        while (!_R_read_end && ch <= ' ') {
            ch = read_char();
        }
        _R_read_ptr -= !_R_read_eof;
        return _R_read_eof;
    };
    static auto read_visible_char = [&] () {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        return ch;
    };
    static auto read_string = [&] (char* s, bool accept_space = false) {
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
    static auto read_int = [&] () {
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
    static auto read_int64 = [&] () {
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

    const int MAX_N = 200 + 5;
    const int MAX_P = 12 + 5;
    const int MAX_2P = 1 << 12 | 5;
    const i64 INF64 = 999999999999999999;
    static int N, M, P;
    static i64 m[MAX_N][MAX_N];
    static int p[MAX_P];
    static i64 f[MAX_2P][MAX_P];
    M = read_int();
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            m[i][j] = INF64;
        }
        m[i][i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int w = read_int();
        if (m[x][y] > w) {
            m[x][y] = w;
            m[y][x] = w;
        }
    }
    for (int k = 1; k <= N; k ++) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                if (m[i][j] > m[i][k] + m[k][j]) {
                    m[i][j] = m[i][k] + m[k][j];
                }
            }
        }
    }
    P = read_int();
    for (int i = 0; i < P; i ++) {
        p[i] = read_int();
    }
    for (int S = 1; S < 1 << P; S ++) {
        for (int i = 0; i < P; i ++) {
            if (S >> i & 1) {
                if (S ^ 1 << i) {
                    f[S][i] = INF64;
                    for (int j = 0; j < P; j ++) {
                        if (i != j && S >> j & 1 && f[S][i] > f[S ^ 1 << i][j] + m[p[i]][p[j]]) {
                            f[S][i] = f[S ^ 1 << i][j] + m[p[i]][p[j]];
                        }
                    }
                } else {
                    f[S][i] = m[1][p[i]];
                }
            }
        }
    }
    i64 ans = INF64;
    for (int i = 0, S = (1 << P) - 1; i < P; i ++) {
        if (ans > f[S][i] + m[p[i]][N]) {
            ans = f[S][i] + m[p[i]][N];
        }
    }
    printf("%lld\n", ans >= INF64 ? -1 : ans);
    return 0;
}