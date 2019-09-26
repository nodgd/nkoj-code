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

    const int MAX_N = 10000000 + 5;
    const int P = 1000000007;
    static int N;
    static int inv[MAX_N], fac[MAX_N], inv_fac[MAX_N];
    map<int, int> f;
    N = read_int();
    inv[1] = 1;
    for (int i = 2; i <= N; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    fac[0] = 1;
    for (int i = 1; i <= N; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    inv_fac[0] = 1;
    for (int i = 1; i <= N; i ++) {
        inv_fac[i] = 1ll * inv_fac[i - 1] * inv[i] % P;
    }
    auto comb = [&] (int n, int m) {
        return m < 0 || m > n ? 0 :  1ll * fac[n] * inv_fac[m] % P * inv_fac[n - m] % P;
    };
    function<int(int)> dp = [&] (int n) {
        if (n <= 2) {
            return 1;
        } else if (f.find(n) != f.end()) {
            return f[n];
        } else {
            int m = 1 << (31 - __builtin_clz(n));
            int l = n >= (m | m >> 1) ? m - 1 : n - (m >> 1);
            return f[n] = 1ll * dp(l) * dp(n - 1 - l) % P * comb(n - 1, l) % P;
        }
    };
    int ans = dp(N);
    printf("%d\n", ans);
    printf("f.size = %u\n", f.size());
    return 0;
}