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
    const int MAX_R = 167167 + 5;
    const int P = 1000000007;
    int N, K, R;
    static int mr[MAX_N];
    static int f_[2][MAX_R], sf[MAX_R];
    N = read_int();
    K = read_int();
    R = read_int();
    int MR = 0;
    if (N < K + K) {
        MR = (N - K + 1) * (N - K + 2) / 2;
    } else {
        MR = K * (K + 1) / 2 + (N - K - K + 1) * K;
    }
    if (R > MR) {
        printf("0\n");
    } else {
        sf[1] = 1;
        for (int i = 1; i <= K; i ++) {
            sf[1] = 1ll * sf[1] * i % P;
        }
        f_[K & 1][1] = sf[1];
        MR = 1;
        for (int i = K + 1; i <= N; i ++) {
            int tmr = MR + min(K, i - K + 1);
            tmr = min(tmr, R - N + i);
            for (int r = MR + 1; r <= tmr; r ++) {
                sf[r] = sf[r - 1];
            }
            MR = tmr;
            auto f = f_[i & 1];
            auto ff = f_[i & 1 ^ 1];
            for (int r = 0; r <= i - K; r ++) {
                f[r] = 0;
            }
            if (i < K + K) {
                for (int r = i - K + 1; r <= MR; r ++) {
                    f[r] = (2ll * (sf[r - 1] - sf[r - i + K - 1] + P) + 1ll * ff[r - i + K - 1] * (K + K - i)) % P;
                }
            } else {
                for (int r = i - K + 1; r <= MR; r ++) {
                    f[r] = (2ll * (sf[r - 1] - sf[r - K - 1] + P) + 1ll * ff[r - K] * (i - K - K)) % P;
                }
            }
            for (int r = 0; r <= i - K; r ++) {
                sf[r] = 0;
            }
            for (int r = i - K + 1; r <= MR; r ++) {
                sf[r] = sf[r - 1] + f[r];
                sf[r] -= sf[r] >= P ? P : 0;
            }
        }
        printf("%d\n", f_[N & 1][R]);
    }
    return 0;
}