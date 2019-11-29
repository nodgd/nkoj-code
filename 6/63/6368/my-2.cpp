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

    const int MAX_N = 500 + 5;
    const int MAX_M = 125000 + 5;
    const int INF32 = 999999999;
    static int N, M;
    struct Edge {
        int x, y, z;
    };
    static Edge e[MAX_M];
    static int dis[MAX_N][MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            dis[i][j] = INF32;
        }
        dis[i][i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int();
        e[i].y = read_int();
        e[i].z = read_int();
        dis[e[i].x][e[i].y] = e[i].z;
        dis[e[i].y][e[i].x] = e[i].z;
    }
    for (int k = 1; k <= N; k ++) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                if (dis[i][j] > dis[i][k] + dis[k][j]) {
                    dis[i][j] = dis[i][k] + dis[k][j];
                }
            }
        }
    }
    for (int i = 1; i <= M; i ++) {
        int dmin = INF32;
        int dmax = 0;
        for (int s = 1; s <= N; s ++) {
            int d = abs(dis[s][e[i].x] - dis[s][e[i].y]);
            dmin = dmin > d ? d : dmin;
            dmax = dmax < d ? d : dmax;
        }
        if (dmin == e[i].z) {
            printf("2\n");
        } else if (dmax < e[i].z) {
            printf("1\n");
        } else {
            printf("3\n");
        }
    }
    return 0;
}