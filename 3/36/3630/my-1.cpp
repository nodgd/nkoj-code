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
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        if (_R_read_eof) {
            return;
        }
        while (ch > ' ' || (ch == ' ' && accept_space)) {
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
    
    const int MAX_N = 100 + 5;
    const int INF32 = 999999999;
    int N, M;
    static int m[MAX_N][MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            m[i][j] = read_int();
        }
    }
    int x1, y1, x2, y2;
    x1 = read_int();
    y1 = read_int();
    x2 = read_int();
    y2 = read_int();
    auto bfs = [&] () {
        static int step[MAX_N][MAX_N][2];
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                step[i][j][0] = INF32;
                step[i][j][1] = INF32;
            }
        }
        struct Node {
            int x, y, d;
            Node(int x_, int y_, int d_): x(x_), y(y_), d(d_) {}
        };
        queue<Node> q;
        q.push(Node(x1, y1, 0));
        q.push(Node(x1, y1, 1));
        step[x1][y1][0] = 0;
        step[x1][y1][1] = 0;
        while (!q.empty()) {
            auto u = q.front();
            q.pop();
            if (u.d == 0) {
                for (int dy = -1; dy <= 1; dy += 2) {
                    for (int y = u.y; y >= 1 && y <= M && m[u.x][y] == 0; y += dy) {
                        Node v(u.x, y, u.d ^ 1);
                        if (step[v.x][v.y][v.d] > step[u.x][u.y][u.d] + 1) {
                            step[v.x][v.y][v.d] = step[u.x][u.y][u.d] + 1;
                            if (v.x == x2 && v.y == y2) {
                                return step[v.x][v.y][v.d] - 1;
                            }
                            q.push(v);
                        }
                    }
                }
            } else {
                for (int dx = -1; dx <= 1; dx += 2) {
                    for (int x = u.x; x >= 1 && x <= N && m[x][u.y] == 0; x += dx) {
                        Node v(x, u.y, u.d ^ 1);
                        if (step[v.x][v.y][v.d] > step[u.x][u.y][u.d] + 1) {
                            step[v.x][v.y][v.d] = step[u.x][u.y][u.d] + 1;
                            if (v.x == x2 && v.y == y2) {
                                return step[v.x][v.y][v.d] - 1;
                            }
                            q.push(v);
                        }
                    }
                }
            }
        }
        return -1;
    };
    printf("%d\n", bfs());
    return 0;
}