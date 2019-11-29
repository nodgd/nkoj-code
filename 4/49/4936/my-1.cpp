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

    const int MAX_N = 10000 + 5;
    const int MAX_M = 200000 + 5;
    const int MAX_K = 10 + 5;
    const int INF32 = 999999999;
    static int N, M, K, st, en;
    static int ey[MAX_M], ez[MAX_M], enext[MAX_M], elast[MAX_N];
    static int dis[MAX_N][MAX_K];
    N = read_int();
    M = read_int();
    K = read_int();
    st = read_int() + 1;
    en = read_int() + 1;
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int() + 1;
        int y = read_int() + 1;
        int z = read_int();
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    priority_queue<pair<int,pair<int,int>>> pq;
    for (int i = 1; i <= N; i ++) {
        for (int k = 0; k <= K; k ++) {
            dis[i][k] = INF32;
        }
    }
    dis[st][0] = 0;
    pq.push(make_pair(0, make_pair(st, 0)));
    while (pq.size()) {
        auto tmp = pq.top();
        pq.pop();
        int u = tmp.second.first;
        int k = tmp.second.second;
        if (-tmp.first != dis[u][k]) {
            continue;
        }
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (dis[v][k] > dis[u][k] + ez[j]) {
                dis[v][k] = dis[u][k] + ez[j];
                pq.push(make_pair(-dis[v][k], make_pair(v, k)));
            }
            if (k < K && dis[v][k + 1] > dis[u][k]) {
                dis[v][k + 1] = dis[u][k];
                pq.push(make_pair(-dis[v][k + 1], make_pair(v, k + 1)));
            }
        }
    }
    int ans = INF32;
    for (int k = 0; k <= K; k ++) {
        ans = ans > dis[en][k] ? dis[en][k] : ans;
    }
    printf("%d\n", ans);
    return 0;
}