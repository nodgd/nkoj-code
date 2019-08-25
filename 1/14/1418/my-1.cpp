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

    const int pn = 10;
    const int LEN = 1000000;
    const int MAX_LEN = LEN + 5;
    const int p[] = {
        0,
        2, 3, 5, 7, 11,
        13, 17, 19, 23, 29,
    };
    static int a[pn + 5];
    i64 L, R, ans_c = 0, ans_v = 0;
    L = read_int64();
    R = read_int64();
    if (R - L <= LEN) {
        static int v[MAX_LEN], c[MAX_LEN];
        for (int i = L; i <= R; i ++) {
            v[i - L] = i;
            c[i - L] = 1;
        }
        for (int i = 2; i * i <= R; i ++) {
            for (int j = ((L - 1) / i + 1) * i, k; j <= R; j += i) {
                for (k = 0; v[j - L] % i == 0; k ++, v[j - L] /= i);
                c[j - L] *= k + 1;
            }
        }
        for (int i = L; i <= R; i ++) {
            c[i - L] *= v[i - L] == 1 ? 1 : 2;
            if (ans_c < c[i - L]) {
                ans_c = c[i - L];
                ans_v = i;
            }
        }
    } else {
        function<void(int, i64, i64)> dfs = [&] (int i, i64 v, i64 c) {
            if (i > pn) {
                return;
            }
            if (L <= v && v <= R) {
                if (ans_c < c || ans_c == c && ans_v > v) {
                    ans_c = c;
                    ans_v = v;
                }
            }
            for (a[i] = 1; a[i] <= a[i - 1]; a[i] ++) {
                v *= p[i];
                if (v > R) {
                    break;
                }
                dfs(i + 1, v, c * (a[i] + 1));
            }
            a[i] = 0;
        };
        a[0] = 999999999;
        dfs(1, 1, 1);
    }
    printf("Between %lld and %lld, %lld has a maximum of %lld divisors.\n", L, R, ans_v, ans_c);
    return 0;
}