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

    const int MAX_N = 10000 + 5;
    const int MAX_LG = 15;
    static int N, M, R, LG;
    static int son[MAX_N], bro[MAX_N];
    static int depth[MAX_N], f[MAX_N][MAX_LG];
    N = read_int();
    for (int i = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        bro[y] = son[x];
        son[x] = y;
        f[y][0] = x;
    }
    function<void(int)> dfs = [&] (int u) {
        depth[u] = depth[f[u][0]] + 1;
        for (int j = 1; ; j ++) {
            f[u][j] = f[f[u][j - 1]][j - 1];
            if (!f[u][j]) {
                LG = LG < j - 1 ? j - 1 : LG;
                break;
            }
        }
        for (int v = son[u]; v; v = bro[v]) {
            dfs(v);
        }
    };
    for (R = 1; f[R][0]; R ++);
    dfs(R);
    auto get_lca = [&] (int u, int v) {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }
        for (int j = LG; j >= 0; j --) {
            if (depth[f[u][j]] >= depth[v]) {
                u = f[u][j];
            }
        }
        if (u == v) {
            return u;
        }
        for (int j = LG; j >= 0; j --) {
            if (f[u][j] != f[v][j]) {
                u = f[u][j];
                v = f[v][j];
            }
        }
        return f[u][0];
    };
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int z = get_lca(x, y);
        printf("%d\n", z);
    }
    return 0;
}