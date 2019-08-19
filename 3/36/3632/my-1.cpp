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
    
    const int MAX_N = 10 + 5;
    const int N = 10;
    static int m[MAX_N][MAX_N];
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            m[i][j] = read_int();
        }
    }
    auto bfs = [&] (int x0, int y0) {
        if (m[x0][y0] == 1) {
            return;
        }
        queue<pair<int, int>> q;
        q.push(make_pair(x0, y0));
        m[x0][y0] = 1;
        const int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
        while (!q.empty()) {
            auto a = q.front();
            q.pop();
            for (int i = 0; i < 4; i ++) {
                auto b = make_pair(a.first + dx[i], a.second + dy[i]);
                if (1 <= b.first && b.first <= N && 1 <= b.second && b.second <= N && m[b.first][b.second] == 0) {
                    m[b.first][b.second] = 1;
                    q.push(b);
                }
            }
        }
    };
    for (int i = 1; i <= N; i ++) {
        bfs(1, i);
        bfs(N, i);
        bfs(i, 1);
        bfs(i, N);
    }
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            ans += !m[i][j];
        }
    }
    printf("%d\n", ans);
    return 0;
}