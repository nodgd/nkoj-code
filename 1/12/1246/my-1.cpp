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

    const int MAX_N = 50000 + 5;
    const int MAX_LG = 17;
    static int N, Q, LG;
    static int lg2[MAX_N];
    static int f[MAX_LG][MAX_N], g[MAX_LG][MAX_N];
    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        f[0][i] = read_int();
        g[0][i] = f[0][i];
    }
    for (int i = 2; i <= N; i ++) {
        lg2[i] = lg2[i >> 1] + 1;
    }
    LG = lg2[N];
    for (int j = 1; j <= LG; j ++) {
        for (int i = 1; i + (1 << j) - 1 <= N; i ++) {
            f[j][i] = max(f[j - 1][i], f[j - 1][i + (1 << j - 1)]);
        }
    }
    for (int j = 1; j <= LG; j ++) {
        for (int i = 1; i + (1 << j) - 1 <= N; i ++) {
            g[j][i] = min(g[j - 1][i], g[j - 1][i + (1 << j - 1)]);
        }
    }
    for (int i = 1; i <= Q; i ++) {
        int l = read_int();
        int r = read_int();
        int j = lg2[r - l + 1];
        int ans = max(f[j][l], f[j][r - (1 << j) + 1]);
        ans -= min(g[j][l], g[j][r - (1 << j) + 1]);
        printf("%d\n", ans);
    }
    return 0;
}