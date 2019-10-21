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

    const int MAX_N = 50 + 5;
    static int N, M, H;
    static int h[MAX_N][MAX_N];
    static int R, C, R0;
    static char res[MAX_N * 3][MAX_N * 4];
    static char block[7][8] = {
        "$$+---+",
        "$/   /|",
        "+---+ |",
        "|   | +",
        "|   |/$",
        "+---+$$",
    };
    N = read_int();
    M = read_int();
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            h[i][j] = read_int();
            H = H < h[i][j] ? h[i][j] : H;
        }
    }
    R = H * 3 + N * 2;
    C = M * 4 + N * 2;
    R0 = R + 1;
    for (int r = 0; r <= R; r ++) {
        for (int c = 0; c <= C; c ++) {
            res[r][c] = '.';
        }
    }
    auto draw_one = [&] (int r0, int c0) {
        R0 = R0 > r0 - 5 ? r0 - 5 : R0;
        for (int r = 0; r < 6; r ++) {
            for (int c = 0; c < 7; c ++) {
                if (block[r][c] != '$') {
                    res[r0 - 5 + r][c0 + c] = block[r][c];
                }
            }
        }
    };
    auto print = [&] () {
        for (int r = R0; r <= R; r ++) {
            printf("%s\n", res[r]);
        }
    };
    for (int k = 0; k < H; k ++) {
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < M; j ++) {
                if (k < h[i][j]) {
                    int r0 = R - k * 3 - (N - 1 - i) * 2;
                    int c0 = j * 4 + (N - 1 - i) * 2;
                    draw_one(r0, c0);
                }
            }
        }
    }
    print();
    return 0;
}