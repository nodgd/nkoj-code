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
    static int N, A, Q, M;
    static int a[MAX_N];
    static int pa[MAX_N], ca[MAX_N];
    N = read_int();
    for (int i = 1; i <= N; i ++) a[i] = read_int();
    for (int i = 1; i <= N; i ++) A = A < a[i] ? a[i] : A;
    for (int i = 1; i <= N; i ++) ca[a[i]] ++;
    for (int i = 1; i <= A; i ++) ca[i] += ca[i - 1];
    for (int i = N; i >= 1; i --) pa[ca[a[i]] --] =  i;
    ca[A + 1] = N;
    // for (int i = 1; i <= N; i ++) ca[i] = 0;
    // for (int i = 1; i <= N; i ++) ca[a[i]] ++;
    // for (int i = 1; i <= N; i ++) ca[i] += ca[i - 1];
    // for (int i = 1; i <= N; i ++) {
    //     printf("i=%d,a=%d,pa=%d\n", i, a[i], pa[i]);
    // }
    // for (int i = 1; i <= A + 1; i ++) {
    //     printf("ca[%d]=%d\n", i, ca[i]);
    // }
    Q = read_int();
    for (int k = 1; k <= Q; k ++) {
        M = read_int();
        int j = 0;
        for (int i = 1; i <= M; i ++) {
            int b = read_int();
            if (b > A) {
                j = N + 1;
            } else {
                auto pa0 = pa + 1 + ca[b];
                auto pa1 = pa + 1 + ca[b + 1];
                auto p = upper_bound(pa0, pa1, j);
                j = p == pa1 ? N + 1 : *p;
            }
        }
        printf(j <= N ? "TAK\n" : "NIE\n");
    }
    return 0;
}