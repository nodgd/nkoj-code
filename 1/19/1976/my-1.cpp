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

    const int MAX_N = 1000 + 5;
    const int MAX_M = 6000 + 5;
    const int INF32 = 999999999;
    static int N, M, X;
    struct Edge {
        int x, y, z, next;
    };
    static Edge e[MAX_M];
    static int elast[MAX_N];
    static int dis1[MAX_N], dis2[MAX_N];
    N = read_int();
    M = read_int();
    X = read_int();
    for (int i = 1; i <= M; i ++) {
        e[i].x = read_int();
        e[i].y = read_int();
        e[i].z = read_int();
        e[i].next = elast[e[i].x];
        elast[e[i].x] = i;
    }
    auto run_dijkstra = [&] (int dis[]) {
        for (int i = 1; i <= N; i ++) {
            dis[i] = INF32;
        }
        priority_queue<pair<int,int>> q;
        dis[X] = 0;
        q.push(make_pair(0, X));
        while (!q.empty()) {
            auto u = q.top();
            q.pop();
            if (dis[u.second] < -u.first) {
                continue;
            }
            for (int j = elast[u.second]; j; j = e[j].next) {
                int v = e[j].y;
                if (dis[v] > dis[u.second] + e[j].z) {
                    dis[v] = dis[u.second] + e[j].z;
                    q.push(make_pair(-dis[v], v));
                }
            }
        }
    };
    run_dijkstra(dis1);
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        swap(e[i].x, e[i].y);
        e[i].next = elast[e[i].x];
        elast[e[i].x] = i;
    }
    run_dijkstra(dis2);
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        int t = dis1[i] + dis2[i];
        ans = ans < t ? t : ans;
    }
    printf("%d\n", ans);
    return 0;
}