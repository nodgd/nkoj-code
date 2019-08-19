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

    const int MAX_N = 5000 + 5;
    const int MAX_M = 40000 + 5;
    const int INF32 = 999999999;
    int N, M, K, st, en;
    static int ez[MAX_N][MAX_N];
    static int ew[MAX_N][MAX_N];
    static int disz[MAX_N], disw[MAX_N];
    static bool dis_ok[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int w = read_int();
        int z = read_int();
        ez[x][y] = z;
        ew[x][y] = w;
        ez[y][x] = z;
        ew[y][x] = w;
    }
    st = read_int();
    en = read_int();
    K = read_int();
    for (int i = 1; i <= N; i ++) {
        disz[i] = INF32;
        disw[i] = INF32;
    }
    disz[st] = 0;
    disw[st] = 0;
    for (int i = 1; i <= N; i ++) {
        int u = -1;
        for (int j = 1; j <= N; j ++) {
            if (!dis_ok[j] && (u == -1 || disz[j] < disz[u])) {
                u = j;
            }
        }
        if (u == -1 || u == en) {
            break;
        }
        dis_ok[u] = true;
        for (int j = 1; j <= N; j ++) {
            if (ez[u][j] && disz[j] > disz[u] + ez[u][j] && K >= disw[u] + ew[u][j]) {
                disz[j] = disz[u] + ez[u][j];
                disw[j] = disw[u] + ew[u][j];
            }
        }
    }
    printf("%d\n", disz[en] < INF32 ? disz[en] : -1);
    return 0;
}