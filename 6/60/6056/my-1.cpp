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

    const int MAX_N = 300 + 5;
    const int MAX_M = 1000 + 5;
    const int MAX_E = 2000 + 5;
    const int INF32 = 999999999;
    static int N, M, E, ans;
    static int gx[MAX_M], gy[MAX_M];
    static int ey[MAX_E], ez[MAX_E], enext[MAX_E], elast[MAX_N];
    static int dis[MAX_N], vd[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        gx[i] = read_int();
        gy[i] = read_int();
    }
    ans = INF32;
    for (int k = 1; k < N; k ++) {
        for (int i = k; i <= N; i ++) {
            elast[i] = 0;
        }
        E = 2;
        auto addpath = [&] (int x, int y, int z) {
            ey[E] = y;
            ez[E] = z;
            enext[E] = elast[x];
            elast[x] = E ++;
            ey[E] = x;
            ez[E] = z;
            enext[E] = elast[y];
            elast[y] = E ++;
        };
        for (int i = 1; i <= M; i ++) {
            int x = gx[i] <= k ? k : gx[i];
            int y = gy[i] <= k ? k : gy[i];
            if (x != y) {
                addpath(x, y, 1);
            }
        }
        for (int i = k; i <= N; i ++) {
            dis[i] = INF32;
        }
        dis[k + 1] = 0;
        queue<int> q;
        q.push(k + 1);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int j = elast[u]; j; j = enext[j]) {
                int v = ey[j];
                if (dis[v] > dis[u] + 1) {
                    dis[v] = dis[u] + 1;
                    q.push(v);
                }
            }
        }
        for (int i = 0; i <= N - k; i ++) {
            vd[i] = 0;
        }
        for (int i = k; i <= N; i ++) {
            vd[dis[i]] ++;
        }
        function<int(int, int)> isap = [&] (int u, int C) {
            if (u == k + 1) {
                return C;
            }
            int c = 0;
            for (int j = elast[u]; j; j = enext[j]) {
                int v = ey[j];
                if (ez[j] > 0 && dis[u] == dis[v] + 1) {
                    int t = isap(v, min(ez[j], C - c));
                    ez[j] -= t;
                    ez[j ^ 1] += t;
                    c += t;
                    if (C == c || dis[k] >= N - k + 1) {
                        return c;
                    }
                }
            }
            if (-- vd[dis[u]] == 0) {
                dis[k] = N - k + 1;
            }
            vd[++ dis[u]] ++;
            return c;
        };
        int res = 0;
        while (dis[k] <= N - k) {
            res += isap(k, INF32);
        }
        ans = ans > res ? res : ans;
    }
    printf("%d\n", ans);
    return 0;
}