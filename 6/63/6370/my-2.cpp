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

    const int MAX_N = 100000 + 5;
    const int MAX_M = 600000 + 5;
    const int MAX_LOG = 20;
    static int N, M, LOG;
    static int ey[MAX_M], enext[MAX_M], elast[MAX_N];
    static int eat[MAX_N], dis[MAX_N], depth[MAX_N], f[MAX_N][MAX_LOG];
    static int ans1[MAX_N], ans2[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        ey[j] = y;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = -x;
        enext[j] = elast[y];
        elast[y] = j ++;
        eat[x] ++;
    }
    auto set_fath = [&] (int i, int fa) {
        depth[i] = depth[fa] + 1;
        f[i][0] = fa;
        for (int j = 1; ; j ++) {
            f[i][j] = f[f[i][j - 1]][j - 1];
            if (!f[i][j]) {
                LOG = LOG < j - 1 ? j - 1 : LOG;
                break;
            }
        }
    };
    auto get_lca = [&] (int u, int v) {
        if (depth[u] < depth[v]) {
            swap(u, v);
        }
        for (int j = LOG; j >= 0; j --) {
            if (depth[f[u][j]] >= depth[v]) {
                u = f[u][j];
            }
        }
        if (u == v) {
            return u;
        }
        for (int j = LOG; j >= 0; j --) {
            if (f[u][j] != f[v][j]) {
                u = f[u][j];
                v = f[v][j];
            }
        }
        return f[u][0];
    };
    queue<int> q;
    for (int i = 1; i <= N; i ++) {
        if (!eat[i]) {
            q.push(i);
            dis[i] = 1;
        }
    }
    depth[N + 1] = 1;
    while (q.size()) {
        int u = q.front();
        q.pop();
        for (int j = elast[u]; j; j = enext[j]) {
            int v = -ey[j];
            if (v > 0) {
                dis[v] = max(dis[v], dis[u] + 1);
                if (!-- eat[v]) {
                    q.push(v);
                }
            }
        }
        int fa = -1;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v > 0) {
                fa = fa == -1 ? v : get_lca(fa, v);
            }
        }
        fa = fa == -1 ? N + 1 : fa;
        set_fath(u, fa);
    }
    for (int i = 1; i <= N; i ++) {
        elast[i] = 0;
    }
    for (int i = 1; i <= N; i ++) {
        int fa = f[i][0];
        assert(fa != 0);
        ey[i] = elast[fa];
        elast[fa] = i;
    }
    function<void(int)> dfs = [&] (int u) {
        ans1[u] = 1;
        ans2[u] = dis[u];
        for (int v = elast[u]; v; v = ey[v]) {
            dfs(v);
            ans1[u] += ans1[v];
            ans2[u] = max(ans2[u], ans2[v]);
        }
    };
    dfs(N + 1);
    for (int i = 1; i <= N; i ++) {
        printf("%d %d\n", ans1[i], ans2[i] - dis[i] + 1);
    }
    return 0;
}