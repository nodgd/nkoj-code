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

    const int MAX_N = 300000 + 5;
    const int MAX_M = 600000 + 5;
    static int N, M, Q;
    static int ey[MAX_M], enext[MAX_M], elast[MAX_N];
    static int dfn[MAX_N], low[MAX_N], dfn_total, st[MAX_N], st_top;
    static int ym[MAX_N], pym[MAX_N];
    static i64 sym[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    for (int i = 1; i <= N; i ++) {
        ym[i] = N;
    }
    function<void(int, int)> dfs_tarjan = [&] (int u, int fa) {
        dfn[u] = ++ dfn_total;
        low[u] = dfn_total;
        st[st_top ++] = u;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                if (!dfn[v]) {
                    dfs_tarjan(v, u);
                    low[u] = low[u] > low[v] ? low[v] : low[u];
                    if (low[v] >= dfn[u]) {
                        register int vmax = u, vmin = u;
                        for (register int t, tn = dfn[v]; st_top && dfn[t = st[st_top - 1]] >= tn; ) {
                            st_top --;
                            vmax = vmax < t ? t : vmax;
                            vmin = vmin > t ? t : vmin;
                        }
                        if (low[v] == dfn[u] && ym[vmin] > vmax - 1) {
                            ym[vmin] = vmax - 1;
                        }
                    }
                } else {
                    low[u] = low[u] > dfn[v] ? dfn[v] : low[u];
                }
            }
        }
    };
    for (int i = 1; i <= N; i ++) {
        if (!dfn[i]) {
            dfs_tarjan(1, 0);
        }
    }
    ym[N + 1] = N + 1;
    for (int i = N; i >= 1; i --) {
        ym[i] = ym[i] > ym[i + 1] ? ym[i + 1] : ym[i];
        pym[ym[i]] = i;
    }
    pym[N + 1] = N + 1;
    for (int i = N; i >= 1; i --) {
        pym[i] = pym[i] ? pym[i] : pym[i + 1];
    }
    for (int i = 1; i <= N; i ++) {
        sym[i] = sym[i - 1] + ym[i] - i + 1;
    }
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        int l = read_int();
        int r = read_int();
        int m = pym[r + 1] - 1;
        m = m < l ? l - 1 : m;
        m = m > r ? r : m;
        i64 ans = sym[m] - sym[l - 1] + 1ll * (r - m + 1) * (r - m) / 2;
        printf("%lld\n", ans);
    }
    return 0;
}