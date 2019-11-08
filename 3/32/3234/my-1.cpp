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

    const int MAX_N = 1000000 + 5;
    const int P = 1234567891;
    static int N, M, ans;
    static int fac[MAX_N], inv[MAX_N], invfac[MAX_N];
    N = read_int();
    M = read_int();
    auto init = [&] (int n) {
        inv[1] = 1;
        for (int i = 2; i <= n; i ++) {
            inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
        }
        fac[0] = 1;
        for (int i = 1; i <= n; i ++) {
            fac[i] = 1ll * fac[i - 1] * i % P;
        }
        invfac[0] = 1;
        for (int i = 1; i <= n; i ++) {
            invfac[i] = 1ll * invfac[i - 1] * inv[i] % P;
        }
    };
    init(N + M);
    auto comb = [&] (int n, int m) {
        if (n < 0 || m < 0 || n < m) {
            return 0;
        } else {
            return (int)(1ull * fac[n] * invfac[m] % P * invfac[n - m] % P);
        }
    };
    for (int x1 = 1; x1 <= N; x1 ++) {
        for (int k = 0; k <= M - 1; k ++) {
            if (N + M - 2 - (k + 1) * x1 < 0) {
                break;
            }
            ans = (ans + 1ll * (k & 1 ? -1 : 1) * comb(M - 1, k) * comb(N + M - 2 - (k + 1) * x1, M - 2)) % P;
            ans += ans < 0 ? P : 0;
        }
    }
    ans += N > 0 && M == 1;
    printf("%d\n", ans);
    return 0;
}