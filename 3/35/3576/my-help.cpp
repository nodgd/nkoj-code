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

    const int MAX_N = 100000 + 5;
    static int N;
    static i64 f[MAX_N][MAX_N][2], ans[MAX_N];
    N = 13;
    ans[0] = f[0][0][0] = 1;
    ans[1] = f[1][0][0] = 1;
    for (int i = 1; i < N; i ++) {
        for (int j = 0; j <= i - 1; j ++) {
            f[i + 1][j - 1][0] += f[i][j][0] * j;
            f[i + 1][j][0] += f[i][j][0] * (i - j - 1);
            f[i + 1][j + 1][1] += f[i][j][0] * 2;
            f[i + 1][j][1] += f[i][j][1];
            f[i + 1][j + 1][1] += f[i][j][1];
            f[i + 1][j - 1][0] += f[i][j][1] * (j - 1);
            f[i + 1][j][0] += f[i][j][1] * (i - j);
        }
        ans[i + 1] = f[i + 1][0][0];
    }
    for (int i = 0; i <= N; i ++) {
        printf("ans[%d]=%d;\n", i, ans[i]);
        continue;
        printf("%2d %20lld  | ", i, ans[i]);
        i64 t = ans[i] - (i - 2) * ans[i - 1];
        printf("%20lld | ", t);
        i64 tt = 0;
        for (int j = 0; j <= i - 1; j ++) {
            tt = ans[j] - tt;
        }
        printf("%20lld %20lld | ", tt * 2, t - tt * 2);
        printf("\n");
    }

    
    return 0;
}