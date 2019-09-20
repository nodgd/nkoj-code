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

    const int MAX_N = 300000 + 5;
    static int fson[MAX_N], bro[MAX_N];
    static int fath[MAX_N], size[MAX_N], depth[MAX_N];
    static int son[MAX_N], anc[MAX_N], nid[MAX_N], id;
    int N = read_int();
    int M = read_int();
    for (int i = 2; i <= N; i ++) {
        int fi = read_int();
        bro[i] = fson[fi];
        fson[fi] = i;
    }
    function<void(int, int)> dfs_1 = [&] (int u, int fa) {
        fath[u] = fa;
        depth[u] = depth[fa] + 1;
        size[u] = 1;
        for (int v = fson[u]; v; v = bro[v]) {
            dfs_1(v, u);
            size[u] += size[v];
            if (size[son[u]] < size[v]) {
                son[u] = v;
            }
        }
    };
    function<void(int, int)> dfs_2 = [&] (int u, int anc_) {
        nid[u] = ++ id;
        anc[u] = anc_;
        if (son[u]) {
            dfs_2(son[u], anc_);
        }
        for (int v = fson[u]; v; v = bro[v]) {
            if (v != son[u]) {
                dfs_2(v, v);
            }
        }
    };
    dfs_1(1, 0);
    dfs_2(1, 1);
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
    auto cmp = [&] (int a, int b) {
        return nid[a] < nid[b];
    };
    set<int, decltype(cmp)> s(cmp);
    for (int i = 1; i <= M; i ++) {
        int a = read_int();
        if (a > 0) {
            if (s.find(a) == s.end()) {
                s.insert(a);
            } else {
                s.erase(a);
            }
        } else {
            a = -a;
            if (s.empty()) {
                printf("0\n");
            } else {
                int ans = -1;
                auto it = s.lower_bound(a);
                if (it != s.end()) {
                    ans = get_lca(a, *it);
                }
                it --;
                if (it != s.end()) {
                    int t = get_lca(a, *it);
                    if (ans == -1 || depth[ans] < depth[t]) {
                        ans = t;
                    }
                }
                printf("%d\n", ans);
            }
        }
    }
    return 0;
}