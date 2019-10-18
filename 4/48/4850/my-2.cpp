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

    const int MAX_N = 500000 + 5;
    const int MAX_M = 400000 + 5;
    static int N, M, S;
    static int ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    static int fath[MAX_N], size[MAX_N], depth[MAX_N];
    static int son[MAX_N], anc[MAX_N], top[MAX_N];
    N = read_int();
    M = read_int();
    S = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    function<void(int, int)> dfs_tcp_1 = [&] (int u, int fa) {
        size[u] = 1;
        fath[u] = fa;
        depth[u] = depth[fa] + 1;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dfs_tcp_1(v, u);
                size[u] += size[v];
                son[u] = size[son[u]] < size[v] ? v : son[u];
            }
        }
    };
    function<void(int, int)> dfs_tcp_2 = [&] (int u, int anc_) {
        anc[u] = anc_;
        if (son[u]) {
            dfs_tcp_2(son[u], anc_);
        }
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fath[u] && v != son[u]) {
                dfs_tcp_2(v, v);
            }
        }
    };
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1; i <= N; i ++) {
        top[i] = i;
    }
    function<int(int)> get_top = [&] (int u) {
        return top[u] == u ? u : top[u] = get_top(top[u]);
    };
    auto get_lca = [&] (int u, int v) {
        while (anc[u] != anc[v]) {
            if (depth[anc[u]] > depth[anc[v]]) {
                u = fath[anc[u]];
            } else {
                v = fath[anc[v]];
            }
        }
        return depth[u] < depth[v] ? u : v;
    };
    i64 ans = 0;
    for (int i = 1; i <= M; i ++) {
        int t = read_int();
        if (top[t] == t) {
            int x = get_lca(S, t);
            ans += depth[t] + depth[S] - depth[x] * 2;
            x = fath[x];
            for (int j = get_top(t); depth[j] > depth[x]; j = get_top(fath[j])) {
                top[j] = x;
            }
            for (int j = get_top(S); depth[j] > depth[x]; j = get_top(fath[j])) {
                top[j] = x;
            }
            S = t;
        }
    }
    printf("%lld\n", ans);
    return 0;
}