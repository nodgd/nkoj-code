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

    const int MAX_N = 100 + 5;
    const int MAX_M = 10000 + 5;
    const int INF32 = 999999999;
    static int K, N, M, S;
    struct Edge {
        int y, z, next;
    };
    static Edge e[MAX_M];
    static int elast[MAX_N], lev[MAX_N];
    static int dis[MAX_N];
    K = read_int();
    N = read_int();
    S = N + 1;
    M = 0;
    auto addpath = [&] (int x, int y, int z) {
        e[++ M].y = y;
        e[M].z = z;
        e[M].next = elast[x];
        elast[x] = M;
    };
    for (int i = 1; i <= N; i ++) {
        addpath(S, i, read_int());
        lev[i] = read_int();
        int n = read_int();
        for (int j = 1; j <= n; j ++) {
            int y = read_int();
            int z = read_int();
            addpath(y, i, z);
        }
    }
    int ans = INF32;
    for (int i = 1; i <= N; i ++) {
        int min_lev = lev[i];
        int max_lev = min_lev + K;
        for (int j = 1; j <= N; j ++) {
            dis[j] = INF32;
        }
        dis[S] = 0;
        priority_queue<pair<int, int>> q;
        q.push(make_pair(0, S));
        while (!q.empty()) {
            int u = q.top().second;
            int du = -q.top().first;
            q.pop();
            if (dis[u] < du) {
                continue;
            }
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (min_lev <= lev[v] && lev[v] <= max_lev && dis[v] > du + e[j].z) {
                    dis[v] = du + e[j].z;
                    q.push(make_pair(-dis[v], v));
                }
            }
        }
        ans = ans > dis[1] ? dis[1] : ans;
    }
    printf("%d\n", ans);
    return 0;
}