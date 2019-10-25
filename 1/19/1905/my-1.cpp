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

    const int MAX_N = 15 + 5;
    const int MAX_2N = 1 << 15 | 5;
    const int INF32 = 999999999;
    static int N, M, ans, n;
    static int m[MAX_N][MAX_N], deg[MAX_N], v[MAX_N];
    static int f[MAX_2N];
    while (true) {
        N = read_int();
        if (N == 0) {
            break;
        }
        M = read_int();
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < N; j ++) {
                m[i][j] = INF32;
            }
            m[i][i] = 0;
            deg[i] = 0;
        }
        ans = 0;
        for (int i = 1; i <= M; i ++) {
            int x = read_int() - 1;
            int y = read_int() - 1;
            deg[x] ++;
            deg[y] ++;
            int z = read_int();
            ans += z;
            if (m[x][y] > z) {
                m[x][y] = z;
                m[y][x] = z;
            }
        }
        for (int k = 0; k < N; k ++) {
            for (int i = 0; i < N; i ++) {
                for (int j = 0; j < N; j ++) {
                    if (m[i][j] > m[i][k] + m[k][j]) {
                        m[i][j] = m[i][k] + m[k][j];
                    }
                }
            }
        }
        n = 0;
        for (int i = 0; i < N; i ++) {
            if (deg[i] & 1) {
                v[n ++] = i;
            }
        }
        f[0] = 0;
        for (int S = 3, i; S < 1 << n; S ++) {
            f[S] = INF32;                    
            for (i = 0; ~S >> i & 1; i ++);
            for (int j = i + 1; j < n; j ++) {
                if (S >> j & 1) {
                    int T = S ^ 1 << i ^ 1 << j;
                    if (f[S] > f[T] + m[v[i]][v[j]]) {
                        f[S] = f[T] + m[v[i]][v[j]];
                    }
                }
            }
        }
        ans += f[(1 << n) - 1];
        printf("%d\n", ans);
    }
    return 0;
}