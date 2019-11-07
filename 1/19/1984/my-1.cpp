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

    const int MAX_N = 1000 + 5;
    const int INF32 = 999999999;
    static int N, V;
    static int a[MAX_N], b[MAX_N];
    static int f[2][MAX_N][2];
    N = read_int();
    V = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        b[i] = read_int();
        b[i] += b[i - 1];
    }
    f[1][V][0] = 0;
    f[1][V][1] = 0;
    for (int k = 2; k <= N; k ++) {
        auto fk = f[k & 1];
        auto ff = f[k & 1 ^ 1];
        for (int l = max(V - k + 1, 1); l <= V && l <= N - k + 1; l ++) {
            int r = l + k - 1;
            fk[l][0] = l == V ? INF32 : min(
                ff[l + 1][0] + (a[l + 1] - a[l]) * (b[l] + b[N] - b[r]),
                ff[l + 1][1] + (a[r] - a[l]) * (b[l] + b[N] - b[r])
            );
            fk[l][1] = r == V ? INF32 : min(
                ff[l][0] + (a[r] - a[l]) * (b[l - 1] + b[N] - b[r - 1]),
                ff[l][1] + (a[r] - a[r - 1]) * (b[l - 1] + b[N] - b[r - 1])
            );
        }
    }
    int ans = min(f[N & 1][1][0], f[N & 1][1][1]);
    printf("%d\n", ans);
    return 0;
}