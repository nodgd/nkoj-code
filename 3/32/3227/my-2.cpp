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

    const int MAX_N = 1000000 + 5;
    static int N, Q;
    static i64 a[MAX_N], b[MAX_N], c[MAX_N];

    N = read_int();
    Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = N; i >= 1; i --) {
        b[i] = a[i] - a[i ^ i & -i];
    }
    for (int i = N; i >= 1; i --) {
        a[i] -= a[i - 1];
    }
    for (int i = 1; i <= N; i ++) {
        c[i] = c[i - 1] + i * a[i];
    }
    for (int i = N; i >= 1; i --) {
        c[i] -= c[i ^ i & -i];
    }
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        if (op == 1) {
            i64 x = read_int();
            for (int j = l; j <= N; j += j & -j) {
                b[j] += x;
            }
            for (int j = r + 1; j <= N; j += j & -j) {
                b[j] -= x;
            }
            i64 xx = x * l;
            for (int j = l; j <= N; j += j & -j) {
                c[j] += xx;
            }
            xx = x * (r + 1);
            for (int j = r + 1; j <= N; j += j & -j) {
                c[j] -= xx;
            }
        } else {
            i64 ans = 0, res = 0;
            for (int j = r; j >= 1; j -= j & -j) {
                res += b[j];
            }
            ans += res * (r + 1);
            res = 0;
            for (int j = r; j >= 1; j -= j & -j) {
                res += c[j];
            }
            ans -= res;
            res = 0;
            for (int j = l - 1; j >= 1; j -= j & -j) {
                res += b[j];
            }
            ans -= res * l;
            res = 0;
            for (int j = l - 1; j >= 1; j -= j & -j) {
                res += c[j];
            }
            ans += res;
            printf("%lld\n", ans);
        }
    }
    return 0;
}