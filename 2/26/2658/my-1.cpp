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

    const int MAX_N = 5000 + 5;
    const int P = 100000000;
    int A, B;
    static char a[MAX_N], b[MAX_N];
    static int f[MAX_N][MAX_N], g[MAX_N][MAX_N];
    read_string(a + 1);
    read_string(b + 1);
    A = strlen(a + 1) - 1;
    B = strlen(b + 1) - 1;
    for (int j = 0; j <= B; j ++) {
        g[0][j] = 1;
    }
    for (int i = 1; i <= A; i ++) {
        g[i][0] = 1;
        for (int j = 1; j <= B; j ++) {
            g[i][j] = 0;
            if (a[i] == b[j]) {
                f[i][j] = f[i - 1][j - 1] + 1;
                g[i][j] = g[i - 1][j - 1];
            } else {
                f[i][j] = max(f[i - 1][j], f[i][j - 1]);
            }
            if (f[i][j] == f[i - 1][j]) {
                g[i][j] += g[i - 1][j];
            }
            if (f[i][j] == f[i][j - 1]) {
                g[i][j] += g[i][j - 1];
            }
            if (f[i][j] == f[i - 1][j - 1]) {
                g[i][j] += P - g[i - 1][j - 1];
            }
            g[i][j] %= P;
        }
    }
    printf("%d\n%d\n", f[A][B], g[A][B]);
    return 0;
}