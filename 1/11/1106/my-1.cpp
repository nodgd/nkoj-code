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

    const int MAX_N = 50 + 5;
    const int INF32 = 999999999;
    int N, M;
    static int edge[MAX_N][MAX_N], emin[MAX_N];
    static bool vis[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            edge[i][j] = INF32;
        }
    }
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        if (edge[x][y] > z) {
            edge[x][y] = z;
            edge[y][x] = z;
        }
    }
    int ans = INF32, sum_emin = 0;
    for (int i = 1; i <= N; i ++) {
        emin[i] = INF32;
        for (int j = 1; j <= N; j ++) {
            emin[i] = emin[i] > edge[i][j] ? edge[i][j] : emin[i];
        }
        sum_emin += emin[i];
    }
    function<void(int, int, int, int)> dfs = [&] (int i, int u, int d, int exd) {
        if (i == N) {
            ans = ans > d + edge[u][1] ? d + edge[u][1] : ans;
            return;
        }
        if (d + exd >= ans) {
            return;
        }
        vis[u] = true;
        for (int v = 1; v <= N; v ++) {
            if (!vis[v] && edge[u][v] < INF32) {
                dfs(i + 1, v, d + edge[u][v], exd - emin[u]);
            }
        }
        vis[u] = false;
    };
    dfs(1, 1, 0, sum_emin);
    if (ans < INF32) {
        printf("%d\n", ans);
    } else {
        printf("NO PATH\n");
    }
    return 0;
}