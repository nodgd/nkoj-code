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

    const int MAX_N = 10 + 5;
    int N;
    static int a[MAX_N][MAX_N];
    static int f[MAX_N][MAX_N][MAX_N];
    N = read_int();
    while (true) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        if (!x && !y && !z) {
            break;
        }
        a[x][y] += z;
    }
    f[1][1][1] = a[1][1];
    for (int s = 3; s <= N + N; s ++) {
        for (int x1 = 1; x1 <= N; x1 ++) {
            int y1 = s - x1;
            if (1 <= y1 && y1 <= N) {
                for (int x2 = 1; x2 <= N; x2 ++) {
                    int y2 = s - x2;
                    if (1 <= y2 && y2 <= N) {
                        int t = -999999999;
                        if (x1 > 1 && x2 > 1) {
                            t = max(t, f[x1 - 1][y1][x2 - 1]);
                        }
                        if (x1 > 1 && y2 > 1) {
                            t = max(t, f[x1 - 1][y1][x2]);
                        }
                        if (y1 > 1 && x2 > 1) {
                            t = max(t, f[x1][y1 - 1][x2 - 1]);
                        }
                        if (y1 > 1 && y2 > 1) {
                            t = max(t, f[x1][y1 - 1][x2]);
                        }
                        t += a[x1][y1];
                        t += x1 == x2 ? 0 : a[x2][y2];
                        f[x1][y1][x2] = t;
                    }
                }
            }
        }
    }
    printf("%d\n", f[N][N][N]);
    return 0;
}