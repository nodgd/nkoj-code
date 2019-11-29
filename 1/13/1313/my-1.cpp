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

    const int MAX_N = 300 + 5;
    static int N, M, A, B;
    static int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    static int fath[MAX_N], dis[MAX_N], hei[MAX_N];
    static int ans, hei_out[MAX_N], vis[MAX_N];
    static deque<int> q;
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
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
    function<void(int, int)> dfs = [&] (int u, int fa) {
        fath[u] = fa;
        hei[u] = 0;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dis[v] = dis[u] + ez[j];
                dfs(v, u);
                hei[u] = max(hei[u], hei[v] + ez[j]);
            }
        }
    };
    dfs(1, 0);
    for (int i = A = 1; i <= N; i ++) {
        A = dis[A] < dis[i] ? i : A;
    }
    dis[A] = 0;
    dfs(A, 0);
    for (int i = B = 1; i <= N; i ++) {
        B = dis[B] < dis[i] ? i : B;
    }
    ans = 999999999;
    for (int u = B, v = B; u; u = fath[u]) {
        vis[u] = 1;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fath[u] && !vis[v]) {
                hei_out[u] = max(hei_out[u], hei[v] + ez[j]);
            }
        }
        while (q.size() && hei_out[q.back()] <= hei_out[u]) {
            q.pop_back();
        }
        q.push_back(u);
        for (; dis[v] - dis[u] > M; v = fath[v]) {
            if (q.front() == v) {
                q.pop_front();
            }
        }
        int tmp = max(hei_out[q.front()], dis[B] - dis[v]);
        tmp = tmp < dis[u] ? dis[u] : tmp;
        ans = ans > tmp ? tmp : ans;
    }
    printf("%d\n", ans);
    return 0;
}