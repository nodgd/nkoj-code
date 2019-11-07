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

    const int MAX_N = 100 + 5;
    const int MAX_M = 10 + 5;
    const int MAX_2M = 1 << 10 | 5;
    static int N, M;
    static char a[MAX_M];
    static int b[MAX_N];
    map<int, int> f[MAX_N];
    map<int, int> FF;
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a);
        for (int j = 0; j < M; j ++) {
            b[i] |= (a[j] == '#') << j;
        }
    }
    f[2][b[2] << 10 | b[1]] = 0;
    for (int i = 3; i <= N; i ++) {
        for (auto it: f[i - 1]) {
            int S1 = it.first >> 10;
            int S2 = it.first & 1023;
            int B = b[i];
            function<void(int, int, int)> dfs_status = [&] (int j, int G, int c) {
                if (j >= M - 1) {
                    int SS1 = G | B;
                    int SS2 = S1 | (G >> 1) * 7;
                    if (!f[i].count(SS1 << 10 | SS2) || f[i][SS1 << 10 | SS2] < it.second + c) {
                        f[i][SS1 << 10 | SS2] = it.second + c;
                    }
                    return;
                }
                dfs_status(j + 1, G, c);
                if (!(S2 >> j & 1) && !(S1 >> j - 1 & 7) && !(B >> j & 1)) {
                    dfs_status(j + 3, G | 1 << j, c + 1);
                }
            };
            dfs_status(1, 0, 0);
        }
        f[i - 1].clear();
    }
    int ans = 0;
    for (auto it: f[N]) {
        ans = ans < it.second ? it.second : ans;
    }
    printf("%d\n", ans);
    return 0;
}