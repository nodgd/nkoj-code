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

    static int K;
    static bool F[16][16][16][16][16][21];
    K = read_int();
    for (int a = 0; a < 16; a ++) {
        for (int b = 0; b < 16; b ++) {
            for (int c = 0; c < 16; c ++) {
                for (int d = 0; d < 16; d ++) {
                    for (int e = 0; e < 16; e ++) {
                        for (int f = 0; f < 16; f ++) {
                            for (int g = 0; g < 16; g ++) {
                                if (F[a][b][c][d][e][0] ||
                                    F[a][b][c][d][f][1] ||
                                    F[a][b][c][d][g][2] ||
                                    F[a][b][c][e][f][3] ||
                                    F[a][b][c][e][g][4] ||
                                    F[a][b][c][f][g][5] ||
                                    F[a][b][d][e][f][6] ||
                                    F[a][b][d][e][g][7] ||
                                    F[a][b][d][f][g][8] ||
                                    F[a][b][e][f][g][9] ||
                                    F[a][c][d][e][f][10] ||
                                    F[a][c][d][e][g][11] ||
                                    F[a][c][d][f][g][12] ||
                                    F[a][c][e][f][g][13] ||
                                    F[a][d][e][f][g][14] ||
                                    F[b][c][d][e][f][15] ||
                                    F[b][c][d][e][g][16] ||
                                    F[b][c][d][f][g][17] ||
                                    F[b][c][e][f][g][18] ||
                                    F[b][d][e][f][g][19] ||
                                    F[c][d][e][f][g][20]
                                ) {
                                    continue;
                                }
                                if (-- K == 0) {
                                    printf("%x%x%x%x%x%x%x\n", a, b, c, d, e, f, g);
                                    return 0;
                                }
                                F[a][b][c][d][e][0] = 1;
                                F[a][b][c][d][f][1] = 1;
                                F[a][b][c][d][g][2] = 1;
                                F[a][b][c][e][f][3] = 1;
                                F[a][b][c][e][g][4] = 1;
                                F[a][b][c][f][g][5] = 1;
                                F[a][b][d][e][f][6] = 1;
                                F[a][b][d][e][g][7] = 1;
                                F[a][b][d][f][g][8] = 1;
                                F[a][b][e][f][g][9] = 1;
                                F[a][c][d][e][f][10] = 1;
                                F[a][c][d][e][g][11] = 1;
                                F[a][c][d][f][g][12] = 1;
                                F[a][c][e][f][g][13] = 1;
                                F[a][d][e][f][g][14] = 1;
                                F[b][c][d][e][f][15] = 1;
                                F[b][c][d][e][g][16] = 1;
                                F[b][c][d][f][g][17] = 1;
                                F[b][c][e][f][g][18] = 1;
                                F[b][d][e][f][g][19] = 1;
                                F[c][d][e][f][g][20] = 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}