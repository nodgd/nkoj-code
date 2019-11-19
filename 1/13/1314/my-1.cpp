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

    const int MAX_V = 5000 + 5;
    const int MAX_K = 50 + 5;
    const int INF32 = 999999999;
    static int N, V, K;
    static int f[MAX_V][MAX_K], fn[MAX_V];
    K = read_int();
    V = read_int();
    N = read_int();
    auto merge = [&] (int f1[], int &fn1, int f2[], int fn2, int t) {
        static int tf[MAX_K];
        for (int i = 1, j = 1, k = 1; k <= K && k <= fn1 + fn2;) {
            if (i <= fn1 && (j > fn2 || f1[i] >= f2[j] + t)) {
                tf[k ++] = f1[i ++];
            } else {
                tf[k ++] = f2[j ++] + t;
            }
        }
        fn1 = fn1 + fn2 <= K ? fn1 + fn2 : K;
        for (int i = 1; i <= fn1; i ++) {
            f1[i] = tf[i];
        }
    };
    for (int j = 0; j <= V; j ++) {
        for (int k = 1; k <= K; k ++) {
            f[j][k] = -INF32;
        }
        fn[j] = 0;
    }
    f[0][1] = 0;
    fn[0] = 1;
    for (int i = 1; i <= N; i ++) {
        int a = read_int();
        int b = read_int();
        for (int j = V; j >= a; j --) {
            merge(f[j], fn[j], f[j - a], fn[j - a], b);
        }
    }
    int ans = 0;
    for (int i = 1; i <= K; i ++) {
        ans += f[V][i];
    }
    printf("%d\n", ans);
    return 0;
}