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

    const int MAX_N = 100000000 + 5;
    const int P = 1000000007;
    static int N;
    struct State {
        i64 i;
        int f[4];
        State() {
            i = 3;
            f[0] = 1;
            f[1] = 1;
            f[2] = 0;
            f[3] = 0;
        }
        void move() {
            i ++;
            int ii = (i - 5) % P + 5;
            int t = (
                1ll * (ii + 1) * f[3] +
                1ll * (ii - 2) * (P - f[2]) +
                1ll * (ii - 5) * (P - f[1]) +
                1ll * (ii - 3) * f[0]
            ) % P;
            f[0] = f[1];
            f[1] = f[2];
            f[2] = f[3];
            f[3] = t;
        }
        void print() {
            printf("(%lld,%lld,%d,%d,%d,%d)", i, i % P, f[0], f[1], f[2], f[3]);
        }
        bool operator == (const State &b) {
            for (int j = 0; j < 4; j ++) {
                if (f[j] != b.f[j]) {
                    return false;
                }
            }
            return true;
        }
    };
    N = MAX_N - 5;
    State a, b;
    for (; b.i != a.i + 2000000014;) {
        b.move();
    }
    for (;;) {
        a.move();
        b.move();
        if (a == b) {
            printf("break: a.i = %lld b.i = %lld\n", a.i, b.i);
            break;
        }
        if (a.i % 1000000 == 0) {
            printf("running: a.i = %lld b.i = %lld\n", a.i, b.i);
        }
    }
    for (int i = 1; i <= 10; i ++) {
        a.print();
        printf("  ");
        b.print();
        printf("\n");
        a.move();
        b.move();
    }
    return 0;
}