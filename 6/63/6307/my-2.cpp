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

    const int MAX_V = 30000 + 5;
    static int N, M, V, ans;
    static int c[MAX_V];
    static i64 sc[MAX_V];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        V = V < x ? x : V;
        c[x] ++;
    }
    for (int i = 1; i <= V; i ++) {
        sc[i] = sc[i - 1] + 1ll * c[i] * i;
    }
    int c1 = 0, c2 = 0, c3 = 0;
    int ans1 = -1, ans2 = -1;
    for (int i = 0; i * 3 <= V && ans1 == -1; i ++) {
        c1 += c[i * 3 + 1];
        c2 += c[i * 3 + 2];
        c3 += c[i * 3 + 3];
        if (c2 * 2 >= M) {
            ans1 = i;
            ans2 = i + (M + 1) / 2;
        } else if (c2 * 2 + c1 >= M) {
            ans1 = i;
            ans2 = i + c2 + (M - c2 * 2);
        } else if (c2 * 2 + c1 + c3 * 3 >= M) {
            int x3 = (M - c1 - c2 * 2 + 2) / 3;
            int m = M - x3 * 3;
            ans1 = i;
            if (c2 * 2 >= m) {
                ans2 = i + x3 * 4 + (m + 1) / 2;
            } else {
                ans2 = i + x3 * 4 + c2 + (m - c2 * 2);
            }
        }
    }
    if (ans1 == -1) {
        printf("-1\n");
    } else {
        printf("%d %d\n", ans1, ans2);
    }
    return 0;
}