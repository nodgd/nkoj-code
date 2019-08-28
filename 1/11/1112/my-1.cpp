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

    const int MAX_H = 40 + 5;
    const int MAX_N = 1600 + 5;
    const int MAX_E = 3200 + 5;
    int W, H, N, E;
    static int a[MAX_H][MAX_H];
    struct Edge {
        int x, y, z;
        bool operator < (const Edge &b) {
            return z < b.z;
        }
    };
    Edge e[MAX_E];
    static int fath[MAX_N];
    W = read_int();
    H = read_int();
    for (int i = 1; i <= H; i ++) {
        for (int j = 1; j <= W; j ++) {
            a[i][j] = read_int();
        }
    }
    N = H * W;
    E = 0;
    for (int i = 1; i <= H; i ++) {
        for (int j = 1; j <= W; j ++) {
            if (i < H) {
                E ++;
                e[E].x = (i - 1) * W + j;
                e[E].y = i * W + j;
                e[E].z = min(a[i][j], a[i + 1][j]);
            }
            if (j < W) {
                E ++;
                e[E].x = (i - 1) * W + j;
                e[E].y = (i - 1) * W + j + 1;
                e[E].z = min(a[i][j], a[i][j + 1]);
            }
        }
    }
    sort(e + 1, e + 1 + E);
    function<int(int)> get_fath = [&] (int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    int ans = 0;
    for (int i = 1, k = 1; i <= E && k < N; i ++) {
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (x != y) {
            k ++;
            ans += e[i].z;
            fath[x] = y;
        }
    }
    printf("%d\n", ans);
    return 0;
}