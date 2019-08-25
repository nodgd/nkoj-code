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

    const int MAX_N = 15 + 5;
    const int INF32 = 999999999;
    int N;
    static int a[MAX_N][MAX_N];
    int dx[8] = {-1, 1, 0, 0};
    int dy[8] = {0, 0, -1, 1};
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] = read_int();
        }
    }
    typedef pair<int, int> Pii;
    auto find_position = [&] (int v)  {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                if (a[i][j] == v) {
                    return make_pair(i, j);
                }
            }
        }
        return make_pair(0, 0);
    };
    Pii pudge = find_position(2);
    a[pudge.first][pudge.second] = 0;
    Pii pugna = find_position(5);
    a[pugna.first][pugna.second] = 0;
    Pii eye = find_position(4);
    for (int i = 0; i < 4; i ++) {
        int x = eye.first + dx[i];
        int y = eye.second + dy[i];
        if (1 <= x && x <= N && 1 <= y && y <= N) {
            a[x][y] = 4;
        }
    }
    int ans = INF32;
    auto bfs = [&] () {
        queue<Pii> q;
        q.push(pudge);
        a[pudge.first][pudge.second] = 10;
        while (!q.empty()) {
            auto u = q.front();
            q.pop();
            if (u.first == pugna.first || 
                u.second == pugna.second || 
                u.first + u.second == pugna.first + pugna.second || 
                u.first - u.second == pugna.first - pugna.second) {
                int t = max(abs(u.first - pugna.first), abs(u.second - pugna.second));
                ans = min(ans, a[u.first][u.second] - 10 + t);
            }
            for (int i = 0; i < 4; i ++) {
                auto v = make_pair(u.first + dx[i], u.second + dy[i]);
                if (1 <= v.first && v.first <= N && 1 <= v.second && v.second <= N && a[v.first][v.second] == 0) {
                    a[v.first][v.second] = a[u.first][u.second] + 1;
                    q.push(v);
                }
            }
        }
    };
    bfs();
    printf("%d\n", ans == INF32 ? -1 : ans);
    return 0;
}