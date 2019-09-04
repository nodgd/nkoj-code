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

    const int MAX_N = 2000 + 5;
    int N, M, A, B;
    static char a[MAX_N][MAX_N];
    static int f[MAX_N][MAX_N], u[MAX_N];
    int ans = 0, ans_x, ans_y;
    N = read_int();
    M = read_int();
    M = N;
    A = read_int();
    B = read_int();
    for (int i = 1; i <= N; i ++) {
        read_string(a[i] + 1);
    }
    auto min3 = [] (int x, int y, int z) {
        x = x > y ? y : x;
        x = x > z ? z : x;
        return x;
    };
    for (int i = 1; i <= N; i ++) {
        int jx = 0;
        for (int j = 1; j <= M; j ++) {
            u[j] = a[i][j] == '0' ? u[j] + 1 : 0;
            jx = u[j] < B ? j : jx;
            if (jx <= j - A) {
                f[i][j] = min3(f[i - B][j], f[i][j - A], f[i - B][j - A]) + 1;
                if (ans < f[i][j]) {
                    ans = f[i][j];
                    ans_x = i;
                    ans_y = j;
                }
            } else {
                f[i][j] = 0;
            }
            // printf("%2d %c", f[i][j], j < M ? ' ' : '\n');
        }
    }
    printf("%d\n", ans * ans * A * B);
    printf("%d %d\n", ans_x - ans * B + 1, ans_y - ans * A + 1);
    return 0;
}