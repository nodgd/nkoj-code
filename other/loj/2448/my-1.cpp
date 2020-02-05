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

    const int MAX_N = 100000 + 5;
    static int N;
    static int a[MAX_N], b[MAX_N];
    static int s1[MAX_N], s1top;
    static int s2[MAX_N], s2top;
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1, k = 1; k <= N;) {
        printf("i=%d,k=%d,a=%d,s1top=%d,s2top=%d\n", i, k, a[i], s1top, s2top);
        printf("s1:");for (int j = 1; j <= s1top; j ++) printf("%d,", s1[j]);printf("\n");
        printf("s2:");for (int j = 1; j <= s2top; j ++) printf("%d,", s2[j]);printf("\n");
        if (i <= N && a[i] == k) {
            b[i] = 1;
            i ++;
            k ++;
        } else if (s1top > 0 && s1[s1top] == k) {
            s1top --;
            k ++;
        } else if (s2top > 0 && s2[s2top] == k) {
            s2top --;
            k ++;
        } else if (i <= N) {
            printf("A\n");
            if (s1top > 0 && s1[s1top] < a[i]) {
                if (s2top > 0 && s2[s2top] < a[i]) {
                    printf("NIE\n");
                    return 0;
                } else {
                    b[i] = 2;
                    s2[++ s2top] = a[i ++];
                    printf("B\n");
                }
            } else {
                if (s2top > 0 && s2[s2top] > a[i]) {
                    b[i] = 1;
                    s1[++ s1top] = a[i ++];
                    printf("C\n");
                } else {
                    if (s1top > 0) {
                        if (s2top > 0) {
                            if (s1[s1top] < s2[s2top]) {
                                b[i] = 2;
                                s2[++ s2top] = a[i ++];
                                printf("D\n");
                            } else {
                                b[i] = 1;
                                s1[++ s1top] = a[i ++];
                                printf("E\n");
                            }
                        } else {
                            if (s1[s1top] < a[i]) {
                                b[i] = 2;
                                s2[++ s2top] = a[i ++];
                                printf("F\n");
                            } else {
                                b[i] = 1;
                                s1[++ s1top] = a[i ++];
                                printf("G\n");
                            }
                        }
                    } else {
                        if (s2top > 0) {
                            if (s2[s2top] < a[i]) {
                                b[i] = 1;
                                s1[++ s1top] = a[i ++];
                                printf("H\n");
                            } else {
                                b[i] = 1;
                                s1[++ s1top] = a[i ++];
                                printf("I\n");
                            }
                        } else {
                            b[i] = 1;
                            s1[++ s1top] = a[i ++];
                            printf("J\n");
                        }
                    }
                }
            }
        } else {
            printf("NIE\n");
            return 0;
        }
    }
    printf("TAK\n");
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", b[i], i < N ? ' ' : '\n');
    }
    return 0;
}