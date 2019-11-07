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

    const int MAX_N = 200 + 5;
    static int N, M, R;
    static int son[MAX_N][2], size[MAX_N];
    static int a[MAX_N], f[MAX_N][MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        int fa = read_int();
        a[i] = read_int();
        if (!fa) {
            R = i;
        } else if (!son[fa][0]) {
            son[fa][0] = i;
        } else {
            son[fa][1] = i;
        }
    }
    function<void(int)> dp = [&] (int u) {
        if (son[u][0]) {
            dp(son[u][0]);
            size[u] += size[son[u][0]];
        }
        if (son[u][1]) {
            dp(son[u][1]);
            size[u] += size[son[u][1]];
        }
        size[u] += 1;
        int s0 = son[u][0], s1 = son[u][1];
        for (int k = 1; k <= size[u] && k <= M; k ++) {
            for (int i = max(0, k - 1 - size[s1]); i <= k - 1 && i <= size[s0]; i ++) {
                if (f[u][k] < f[s0][i] + f[s1][k - 1 - i] + a[u]) {
                    f[u][k] = f[s0][i] + f[s1][k - 1 - i] + a[u];
                }
            }
        }
    };
    dp(R);
    printf("%d\n", f[R][M]);
    return 0;
}