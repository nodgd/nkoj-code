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
    
    const int MAX_N = 500 + 5;
    const int MAX_M = 100 + 5;
    const int INF32 = 999999999;
    int M, N;
    static int bus_n[MAX_M];
    static int bus[MAX_M][MAX_N];
    M = read_int();
    N = read_int();
    for (int i = 1; i <= M; i ++) {
        static char line[MAX_N * 8];
        read_string(line, true);
        for (int j = 0; line[j] >= ' '; ) {
            for (; line[j] == ' '; j ++);
            if (line[j] > ' ') {
                sscanf(line + j, "%d", &bus[i][++ bus_n[i]]);
                for (; line[j] > ' '; j ++);
            }
        }
    }
    auto bfs = [&] (int st, int en) {
        if (st == en) {
            return 0;
        }
        auto find_station = [&] (int i, int j) {
            for (int k = 1; k <= bus_n[i]; k ++) {
                if (bus[i][k] == j) {
                    return k;
                }
            }
            return bus_n[i] + 1;
        };
        static int step[MAX_N];
        for (int i = 1; i <= N; i ++) {
            step[i] = INF32;
        }
        queue<int> q;
        q.push(st);
        step[st] = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int i = 1; i <= M; i ++) {
                for (int j = find_station(i, u) + 1; j <= bus_n[i]; j ++) {
                    int v = bus[i][j];
                    if (step[v] > step[u] + 1) {
                        step[v] = step[u] + 1;
                        if (v == en) {
                            return step[v] - 1;
                        }
                        q.push(v);
                    }
                }
            }
        }
        return -1;
    };
    int ans = bfs(1, N);
    if (ans == -1) {
        printf("NO\n");
    } else {
        printf("%d\n", bfs(1, N));
    }
    return 0;
}