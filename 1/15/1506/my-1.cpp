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

    const int MAX_N = 6000 + 5;
    const int MAX_M = 20000 + 5;
    static int N, M;
    static int ey[MAX_M], enext[MAX_M], elast[MAX_N];
    static int deg[MAX_N], salary[MAX_N];
    static int q[MAX_N], q_head, q_tail;
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        ey[i] = read_int();
        enext[i] = elast[x];
        elast[x] = i;
        deg[ey[i]] ++;
    }
    for (int i = 1; i <= N; i ++) {
        if (deg[i] == 0) {
            q[++ q_tail] = i;
        }
    }
    while (q_head != q_tail) {
        int u = q[++ q_head];
        for (int j = elast[u]; j; j = enext[j]) {
            if (-- deg[ey[j]] == 0) {
                q[++ q_tail] = ey[j];
            }
        }
    }
    if (q_head != N) {
        printf("no solution\n");
    } else {
        for (int i = 1; i <= N; i ++) {
            salary[i] = 100;
        }
        int ans = 0;
        for (int i = N; i >= 1; i --) {
            int x = q[i];
            for (int j = elast[x]; j; j = enext[j]) {
                salary[x] = max(salary[x], salary[ey[j]] + 1);
            }
            ans += salary[x];
        }
        printf("%d\n", ans);
    }
    return 0;
}