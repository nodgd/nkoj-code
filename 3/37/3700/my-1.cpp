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
    const int MAX_N = 8 + 5;
    const int MAX_2N = 1 << 8 | 5;
    const int INF32 = 999999999;
    static int NS, M, N;
    static int f[MAX_2N][MAX_2N];
    static char tmp[1000];
    NS = read_int();
    M = read_int();
    N = read_int();
    for (int S1 = 0; S1 < 1 << NS; S1 ++) {
        for (int S2 = 0; S2 < 1 << NS; S2 ++) {
            f[S1][S2] = INF32;
        }
    }
    if (1) {
        int sum = 0;
        int S1 = 0, S2 = 0;
        for (int i = 1; i <= M; i ++) {
            sum += read_int();
            int T = 0;
            read_string(tmp, true);
            for (int j = 0, x; tmp[j] >= ' '; ) {
                for (; tmp[j] == ' '; j ++);
                if (tmp[j] > ' ') {
                    sscanf(tmp + j, "%d", &x);
                    for (; tmp[j] > ' '; j ++);
                    T |= 1 << x - 1;
                }
            }
            S2 |= S1 & T;
            S1 |= T;
        }
        f[S1][S2] = sum;
    }
    for (int i = 1; i <= N; i ++) {
        int sa = read_int();
        int T = 0;
        read_string(tmp, true);
        for (int j = 0, x; tmp[j] >= ' '; ) {
            for (; tmp[j] == ' '; j ++);
            if (tmp[j] > ' ') {
                sscanf(tmp + j, "%d", &x);
                for (; tmp[j] > ' '; j ++);
                T |= 1 << x - 1;
            }
        }
        for (int S1 = (1 << NS) - 1; S1 >= 0; S1 --) {
            for (int S2 = (1 << NS) - 1; S2 >= 0; S2 --) {
                if ((S1 ^ S2) & S2) {
                    continue;
                }
                if (f[S1 | T][S2 | S1 & T] > f[S1][S2] + sa) {
                    f[S1 | T][S2 | S1 & T] = f[S1][S2] + sa;
                }
            }
        }
    }
    printf("%d\n", f[(1 << NS) - 1][(1 << NS) - 1]);
    return 0;
}