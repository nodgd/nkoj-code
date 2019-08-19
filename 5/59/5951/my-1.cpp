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
    auto read_string = [&] (char* s) {
        char ch = read_char();
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        if (_R_read_eof) {
            return;
        }
        while (ch > ' ') {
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

    const int MAX_N = 200000 + 5;
    const int MAX_E = 400000 + 5;
    struct Edge {
        int y, next;
        Edge() : y(0), next(0) {}
    };
    int N, M;
    static Edge e[MAX_E];
    static int elast[MAX_N];
    static int color[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        auto add_edge = [&] (int x, int y) {
            e[j].y = y;
            e[j].next = elast[x];
            elast[x] = j ++;
        };
        int x = read_int();
        int y = read_int();
        add_edge(x, y);
        add_edge(y, x);
    }
    for (int i = 1; i <= N; i ++) {
        color[i] = read_int();
    }
    auto find_farthest_node = [&] (int ro) {
        pair<int, int> res = make_pair(0, ro);
        function<void(int, int, int)> dfs = [&] (int u, int fa, int d) {
            res = max(res, make_pair(d, u));
            for (int j = elast[u], v; j; j = e[j].next) {
                if ((v = e[j].y) != fa) {
                    dfs(v, u, d + 1);
                }
            }
        };
        dfs(ro, 0, 0);
        return res.second;
    };
    int ro_a = find_farthest_node(1);
    int ro_b = find_farthest_node(ro_a);
    // printf("ro_a = %d, ro_b = %d\n", ro_a, ro_b);
    static int depth[MAX_N], height[MAX_N], son[MAX_N];
    static int ans[MAX_N];
    auto solve_from_node = [&] (int ro) {
        function<void(int, int)> dfs_init = [&] (int u, int fa) {
            depth[u] = depth[fa] + 1;
            son[u] = 0;
            for (int j = elast[u], v; j; j = e[j].next) {
                if ((v = e[j].y) != fa) {
                    dfs_init(v, u);
                    son[u] = height[son[u]] < height[v] ? v : son[u];
                }
            }
            height[u] = height[son[u]] + 1;
        };
        // printf("solve_from_node(%d) aaa\n", ro);
        dfs_init(ro, 0);
        stack<int> s;
        int cnt = 0;
        static int c[MAX_N];
        for (int i = 1; i <= M; i ++) {
            c[i] = 0;
        }
        function<void(int, int)> dfs_solve = [&] (int u, int fa) {
            // printf("dfs_solve(%d, %d) s.size()=%u\n", u, fa, s.size());
            if (0) {
                auto ss = s;
                printf("    s:");
                while (!ss.empty()) {
                    printf("%d,", ss.top());
                    ss.pop();
                }
                printf("\n");
            }
            if (son[u]) {
                int max_hei = 0;
                for (int j = elast[u], v; j; j = e[j].next) {
                    max_hei = (v = e[j].y) != fa && v != son[u] && max_hei < height[v] ? height[v] : max_hei;
                }
                while (!s.empty() && depth[u] - depth[s.top()] <= max_hei) {
                    cnt -= c[color[s.top()]] -- == 1;
                    s.pop();
                }
                s.push(u);
                cnt += ++ c[color[u]] == 1;
                dfs_solve(son[u], u);
                for (int j = elast[u], v; j; j = e[j].next) {
                    if ((v = e[j].y) != fa && v != son[u]) {
                        while (!s.empty() && depth[u] - depth[s.top()] <= height[son[u]]) {
                            cnt -= c[color[s.top()]] -- == 1;
                            s.pop();
                        }
                        s.push(u);
                        cnt += ++ c[color[u]] == 1;
                        dfs_solve(v, u);
                    }
                }
            }
            while (!s.empty() && depth[u] - depth[s.top()] < height[u]) {
                cnt -= c[color[s.top()]] -- == 1;
                s.pop();
            }
            ans[u] = max(ans[u], cnt);
            if (0) {
                auto ss = s;
                printf("    u = %d s:", u);
                while (!ss.empty()) {
                    printf("%d,", ss.top());
                    ss.pop();
                }
                printf("\n");
            }
        };
        // printf("solve_from_node(%d) bbb\n", ro);
        dfs_solve(ro, 0);
        // printf("solve_from_node(%d) ccc\n", ro);
    };
    solve_from_node(ro_a);
    solve_from_node(ro_b);
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}