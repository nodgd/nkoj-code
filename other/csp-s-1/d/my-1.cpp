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

    const int MAX_N = 100000 + 5;
    const int MAX_M = 200000 + 5;
    static int N, Q;
    static int a[MAX_N], b[MAX_N];
    static int ey[MAX_M], enext[MAX_M], elast[MAX_N];
    static int fath[MAX_N], size[MAX_N], depth[MAX_N];
    static int son[MAX_N], anc[MAX_N], lid[MAX_N], rid[MAX_N], id;
    static int va[MAX_M], vb[MAX_M];
    static pair<int, int> qab[MAX_N];
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    for (int i = 1; i <= N; i ++) {
        b[i] = read_int();
    }
    for (int i = 1, j = 1; i <= N; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    function<void(int, int)> dfs_tcp_0 = [&] (int u, int fa) {
        fath[u] = fa;
        size[u] = 1;
        depth[u] = depth[fa] + 1;
        son[u] = 0;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dfs_tcp_0(v, u);
                size[u] += size[v];
                son[u] = size[son[u]] < size[v] ? v : son[u];
            }
        }
    };
    function<void(int, int)> dfs_tcp_1 = [&] (int u, int anc_) {
        anc[u] = anc_;
        lid[u] = ++ id;
        if (son[u]) {
            dfs_tcp_1(son[u], anc_);
        }
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fath[u] && v != son[u]) {
                dfs_tcp_1(v, v);
            }
        }
        rid[u] = id;
    };
    dfs_tcp_0(1, 0);
    dfs_tcp_1(1, 1);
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
    for (int i = 1; i <= N; i ++) {
        int j = lid[i];
        va[j] = a[i];
        va[j + N] = a[i];
        vb[j] = b[i];
        vb[j + N] = b[i];
    }
    Q = read_int();
    auto query = [&] (int l, int r, i64 hp) {
        int n = r - l + 1;
        for (int i = l; i <= r; i ++) {
            qab[i - l + 1] = make_pair(va[i], vb[i]);
        }
        auto cmp = [] (const pair<int, int> &x, const pair<int, int> &y) {
            if (x.first <= x.second) {
                if (y.first <= y.second) {
                    return x.first < y.first;
                } else {
                    return true;
                }
            } else {
                if (y.first <= y.second) {
                    return false;
                } else {
                    return x.second > y.second;
                }
            }
        };
        sort(qab + 1, qab + 1 + n);
        for (int i = 1; i <= n; i ++) {
            if (hp <= qab[i].first) {
                return false;
            }
            hp = hp - qab[i].first + qab[i].second;
        }
        return true;
    };
    for (int i = 1; i <= Q; i ++) {
        int ro = read_int();
        int u = read_int();
        i64 hp = read_int();
        bool res = 0;
        if (ro == u) {
            res = query(1, N, hp);
        } else if (get_lca(ro, u) == u) {
            res = query(rid[u] + 1, lid[u] + N, hp);
        } else {
            res = query(lid[u], rid[u], hp);
        }
        printf(res ? "yes\n" : "no\n");
    }
    return 0;
}