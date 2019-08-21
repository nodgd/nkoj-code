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

    const int INF32 = 0x7fffffff;
    int x[4];
    bool ans = false;
    for (int i = 0; i < 4; i ++) {
        x[i] = read_int();
    }
    function<void(int)> dfs = [&] (int n) {
        // for (int i = 4; i >= n; i --) {
        //     printf("    ");
        // }
        // printf("n = %d : ", n);
        // for (int i = 0; i < 4; i ++) {
        //     if (x[i] != INF32) {
        //         printf("%d ", x[i]);
        //     }
        // }
        // printf("\n");
        if (n == 1) {
            ans = ans || x[3] == 24;
            return;
        }
        for (int i = 0; i < 4; i ++) {
            if (x[i] != INF32) {
                int a = x[i];
                x[i] = INF32;
                for (int j = i + 1; j < 4; j ++) {
                    if (x[j] != INF32) {
                        int b = x[j];
                        x[j] = a + b;
                        dfs(n - 1);
                        if (ans) {
                            return;
                        }
                        x[j] = a - b;
                        dfs(n - 1);
                        if (ans) {
                            return;
                        }
                        x[j] = b - a;
                        dfs(n - 1);
                        if (ans) {
                            return;
                        }
                        x[j] = a * b;
                        dfs(n - 1);
                        if (ans) {
                            return;
                        }
                        if (b && a % b == 0) {
                            x[j] = a / b;
                            dfs(n - 1);
                        }
                        if (ans) {
                            return;
                        }
                        if (a && b % a == 0) {
                            x[j] = b / a;
                            dfs(n - 1);
                        }
                        if (ans) {
                            return;
                        }
                        x[j] = b;
                    }
                }
                x[i] = a;
            }
        }
    };
    dfs(4);
    printf(ans ? "yes\n" : "No answer!\n");
    return 0;
}