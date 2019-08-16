#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <ctime>
#include <algorithm>
#include <iostream>
#include <string>
#include <tuple>
#include <vector>
#include <stack>
#include <queue>
#include <set>
#include <map>
#include <functional>

using namespace std;

int main() {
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

    const int MAX_N = 100000 + 5;
    int N, M, C, Case, ans_n;
    static int a[MAX_N], p[MAX_N], ans_i[MAX_N];
    static int b[MAX_N], bp[MAX_N], bf[MAX_N];
    Case = read_int();
    C = read_int();
    while (Case --) {
        N = read_int();
        M = read_int();
        for (int i = 1; i <= N; i ++) {
            a[i] = read_int();
        }
        for (int i = 1; i <= C; i ++) {
            bp[i] = 0;
        }
        for (int i = 1; i <= M; i ++) {
            b[i] = read_int();
            if (bp[b[i]] == 0) {
                bp[b[i]] = i;
            }
        }
        for (int i = 1; i <= C; i ++) {
            p[i] = 0;
        }
        p[b[1]] = 1;
        bf[1] = 0;
        for (int i = 2, j = 0; i <= M; i ++) {
            auto cmp = [&] () {
                if (i - j <= p[b[i]] && p[b[i]] <= i - 1) {
                    return b[p[b[i]] - i + j + 1] == b[j + 1];
                } else {
                    return bp[b[j + 1]] == j + 1;
                }
            };
            for (; j >= 1 && !cmp(); j = bf[j]);
            j += cmp();
            bf[i] = j;
            p[b[i]] = i;
        }
        for (int i = 1; i <= C; i ++) {
            p[i] = 0;
        }
        ans_n = 0;
        for (int i = 1, j = 0; i <= N; i ++) {
            auto cmp = [&] () {
                if (i - j <= p[a[i]] && p[a[i]] <= i - 1) {
                    return b[p[a[i]] - i + j + 1] == b[j + 1];
                } else {
                    return bp[b[j + 1]] == j + 1;
                }
            };
            for (; j >= 1 && !cmp(); j = bf[j]);
            j += cmp();
            p[a[i]] = i;
            if (j == M) {
                ans_i[++ ans_n] = i - M + 1;
                j = bf[j];
            }
        }
        printf("%d\n", ans_n);
        for (int i = 1; i <= ans_n; i ++) {
            printf("%d%c", ans_i[i], i < ans_n ? ' ' : '\n');
        }
    }
    return 0;
}