#include <stdio.h>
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

    const int MAX_N = 400000 + 5;
    const int MAX_M = 2000000 + 5;
    const i64 INF64 = 999999999999999999ll;
    static int N, M, A, B;
    struct Edge {
        int y, z, next;
    };
    static Edge e[MAX_M];
    static int elast[MAX_N], h[MAX_N], ph[MAX_N], hn;
    static i64 dis[MAX_N];

    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        e[i].y = read_int();
        e[i].z = read_int();
        e[i].next = elast[x];
        elast[x] = i;
    }
    A = read_int();
    B = read_int();
    for (int i = 1; i <= N; i ++) {
        dis[i] = INF64;
        h[i] = i;
        ph[i] = i;
    }
    hn = N;
    dis[A] = 0;
    auto heap_shift_up = [&] (int i) {
        int t = h[i];
        int j = i >> 1;
        while (j >= 1) {
            if (dis[t] < dis[h[j]]) {
                h[i] = h[j];
                ph[h[i]] = i;
                i = j;
                j = i >> 1;
            } else {
                break;
            }
        }
        h[i] = t;
        ph[t] = i;
    };
    auto heap_shift_down = [&] (int i) {
        int t = h[i];
        int j = i << 1;
        while (j <= hn) {
            if (j < hn && dis[h[j]] > dis[h[j + 1]]) {
                j ++;
            }
            if (dis[t] > dis[h[j]]) {
                h[i] = h[j];
                ph[h[i]] = i;
                i = j;
                j = i << 1;
            } else {
                break;
            }
        }
        h[i] = t;
        ph[t] = i;
    };
    heap_shift_up(A);
    for (int i = 1; i <= N; i ++) {
        int u = h[1];
        ph[u] = 0;
        h[1] = h[hn];
        h[hn] = 0;
        hn --;
        ph[h[1]] = 1;
        heap_shift_down(1);
        if (u == B) {
            break;
        }
        i64 disu = dis[u];
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > disu + e[j].z) {
                dis[v] = disu + e[j].z;
                heap_shift_up(ph[v]);
            }
        }
    }
    printf("%lld\n", dis[B]);
    return 0;
}