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
    auto read_string = [&] (char* s) {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        if (_R_read_eof) {
            return;
        }
        while (ch > ' ') {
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
    
    const int MAX_V = 25 + 5;
    const int MAX_G = 15 + 5;
    int V, G;
    static int a[MAX_V], b[MAX_G][MAX_V];
    V = read_int();
    for (int i = 0; i < V; i ++) {
        a[i] = read_int();
    }
    G = read_int();
    for (int i = 0; i < G; i ++) {
        for (int j = 0; j < V; j ++) {
            b[i][j] = read_int();
        }
    }
    int ans_cnt = G + 1, ans_set = 0;
    for (int s = 0; s < 1 << G; s ++) {
        int c = 0;
        for (int x = s; x; x >>= 1) {
            c += x & 1;
        }
        if (c >= ans_cnt) {
            continue;
        }
        bool ok = true;
        for (int i = 0; i < V; i ++) {
            int t = 0;
            for (int j = 0; j < G; j ++) {
                if (s >> j & 1) {
                    t += b[j][i];
                }
            }
            if (t < a[i]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            ans_cnt = c;
            ans_set = s;
        }
    }
    printf("%d\n", ans_cnt);
    for (int j = 0; j < G; j ++) {
        if (ans_set >> j & 1) {
            printf("%d ", j + 1);
        }
    }
    printf("\n");
    return 0;
}