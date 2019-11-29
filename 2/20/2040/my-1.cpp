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

    const int MAX_N = 30 + 5;
    const int MAX_C = 10 + 5;
    const int MAX_A = 900 + 5;
    const int P = 1000000009;
    static int N, M, C;
    static int a[MAX_C];
    static int c[MAX_A][MAX_A];
    static int f[MAX_C][MAX_N][MAX_N], g[MAX_C][MAX_N][MAX_N];
    N = read_int();
    M = read_int();
    C = read_int();
    for (int i = 1; i <= C; i ++) {
        a[i] = read_int();
    }
    c[0][0] = 1;
    for (int i = 1; i <= N * M; i ++) {
        c[i][0] = 1;
        for (int j = 1; j <= i; j ++) {
            c[i][j] = c[i - 1][j - 1] + c[i - 1][j];
            c[i][j] -= c[i][j] >= P ? P : 0;
        }
    }
    g[0][0][0] = 1;
    for (int i = 1; i <= C; i ++) {
        int ai = a[i];
        for (int x = 1; x <= N && x <= ai; x ++) {
            for (int y = 1; y <= M && y <= ai; y ++) {
                int tmp = c[x * y][ai];
                for (int u = 1; u <= x; u ++) {
                    for (int v = 1; v <= y; v ++) {
                        if (u != x || v != y) {
                            tmp = (tmp - 1ll * f[i][u][v] * c[x][u] % P * c[y][v]) % P;
                        }
                    }
                }
                f[i][x][y] = tmp < 0 ? tmp + P : tmp;
            }
        }
        for (int X = 1; X <= N; X ++) {
            for (int Y = 1; Y <= M; Y ++) {
                int tmp = 0;
                for (int x = 1; x <= X && x <= ai; x ++) {
                    for (int y = 1; y <= Y && y <= ai; y ++) {
                        tmp = (tmp + 1ll * f[i][x][y] * g[i - 1][X - x][Y - y] % P * c[X][x] % P * c[Y][y]) % P;
                    }
                }
                g[i][X][Y] = tmp;
            }
        }
    }
    int ans = 0;
    for (int X = 1; X <= N; X ++) {
        for (int Y = 1; Y <= M; Y ++) {
            ans = (ans + 1ll * g[C][X][Y] * c[N][X] % P * c[M][Y]) % P;
        }
    }
    printf("%d\n", ans);
    return 0;
}