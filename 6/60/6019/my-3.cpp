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

    const int MAX_N = 456789 + 5;
    const int MAX_V = 1 << 20;
    int N, K = 6, K6;
    static int a[MAX_N], ans[MAX_N];
    static u64 f[MAX_V / 64], fx[64];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        a[i] ^= a[i - 1];
        for (; 1 << K <= a[i]; K ++);
    }
    K6 = K - 6;
    fx[0] = 1;
    for (int x = 1; x < 64; x ++) {
        int x0 = x & -x, x1 = x ^ x0;
        fx[x] = fx[x1] | fx[x1] << x0;
    }
    auto modify = [&] (int x) {
        u64 f0 = fx[x & 0x3f];
        x >>= 6;
        if ((f[x] & f0) == f0) {
            return;
        }
        queue<int> q;
        q.push(x | 0 << K6);
        f[x] |= f0;
        while (!q.empty()) {
            x = q.front();
            q.pop();
            int j = x >> K6;
            x &= (1 << K6) - 1;
            for (; j < K6; j ++) {
                if (x >> j & 1) {
                    int y = x ^ 1 << j;
                    if ((f[y] & f0) != f0) {
                        f[y] |= f0;
                        q.push(y | j + 1 << K6);
                    }
                }
            }
        }
    };
    modify(a[0]);
    for (int i = 1; i <= N; i ++) {
        modify(a[i]);
        ans[i] = [&] (int ai) {
            int x = 0;
            for (int j = K - 1; j >= 0; j --) {
                if (!(ai >> j & 1)) {
                    int y = x | 1 << j;
                    x |= (f[y >> 6] >> (y & 0x3f) & 1) << j;
                }
            }
            return x * 2 + ai;
        } (a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}