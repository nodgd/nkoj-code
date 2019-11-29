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

    const int MAX_N = 10 + 5;
    const int MAX_2N = 1 << 10 | 5;
    const int MAX_LEN = 10 + 5;
    static int N;
    static int len[MAX_N];
    static char word[MAX_N][MAX_LEN];
    static int m[MAX_N][MAX_N];
    static int f[MAX_2N][MAX_N];
    while (N = read_int()) {
        for (int i = 0; i < N; i ++) {
            read_string(word[i]);
            len[i] = strlen(word[i]);
        }
        auto get_cost = [&] (char a[], int alen, char b[], int blen) {
            static int f[MAX_LEN][MAX_LEN];
            for (int i = 0; i <= alen; i ++) {
                f[i][blen] = 0;
            }
            for (int j = 0; j <= blen; j ++) {
                f[alen][j] = 0;
            }
            int res = 0;
            for (int i = alen - 1; i >= 0; i --) {
                for (int j = blen - 1; j >= 0; j --) {
                    f[i][j] = a[i] == b[j] ? f[i + 1][j + 1] + 1 : 0;
                    res = res < f[i][j] ? f[i][j] : res;
                }
            }
            return res;
        };
        for (int i = 0; i < N; i ++) {
            for (int j = 0; j < i; j ++) {
                m[i][j] = get_cost(word[i], len[i], word[j], len[j]);
                m[j][i] = m[i][j];
            }
        }
        for (int S = 1; S < 1 << N; S ++) {
            if (S & S - 1) {
                for (int i = 0; i < N; i ++) {
                    f[S][i] = 0;
                    if (S >> i & 1) {
                        for (int j = 0; j < N; j ++) {
                            if (i != j && S >> j & 1 && f[S][i] < f[S ^ 1 << i][j] + m[j][i]) {
                                f[S][i] = f[S ^ 1 << i][j] + m[j][i];
                            }
                        }
                    }
                }
            } else {
                for (int i = 0; i < N; i ++) {
                    f[S][i] = 0;
                }
            }
        }
        int ans = 0;
        for (int i = 0, S = (1 << N) - 1; i < N; i ++) {
            if (ans < f[S][i]) {
                ans = f[S][i];
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}