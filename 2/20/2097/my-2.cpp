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

    typedef pair<int, int> Pii;
    const int MAX_N = 100 + 5;
    const int MAX_DCC = 10000 + 5;
    const int MAX_DCC_TV = 20000 + 5;
    const int MAX_DCC_TE = 40000 + 5;
    const int MAX_DIJ_V = 40000 + 5;
    const int MAX_DIJ_E = 160000 + 5;
    const int INF32 = 999999999;
    static int N, M;
    static char m[MAX_N][MAX_N];
    static int dx[4] = {0, -1, 0, 1}, dy[4] = {1, 0, -1, 0};
    int TV, R;
    static int tvid[MAX_N][MAX_N], ro[MAX_DCC];
    static int fath[MAX_DCC_TV], depth[MAX_DCC_TV], anc[MAX_DCC_TV];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        read_string(m[i] + 1);
    }
    Pii pa, pb, pc;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (m[i][j] == 'M') {
                pa = make_pair(i, j);
                m[i][j] = 'w';
            } else if (m[i][j] == 'P') {
                pb = make_pair(i, j);
                m[i][j] = 'w';
            } else if (m[i][j] == 'K') {
                pc = make_pair(i, j);
                m[i][j] = 'w';
            }
        }
    }
    auto create_dcc_tree = [&] () {
        int V = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (m[i][j] == 'w') {
                    tvid[i][j] = ++ V;
                }
            }
        }
        struct Edge {
            int y, next;
            Edge() : y(0), next(0) {}
        };
        int D = 0, dfn_total = 0, TE = 0;
        static int dfn[MAX_DCC], low[MAX_DCC];
        static Edge e[MAX_DCC_TE];
        static int elast[MAX_DCC_TV], ro[MAX_DCC];
        stack<int> s;
        auto add_tree_edge = [&] (int x, int y) {
            e[++ TE].y = y;
            e[TE].next = elast[x];
            elast[x] = TE;
            e[++ TE].y = x;
            e[TE].next = elast[y];
            elast[y] = TE;
        };
        auto new_dcc = [&] (int z) {
            D ++;
            add_tree_edge(z, V + D);
            while (!s.empty() && s.top() != z) {
                add_tree_edge(s.top(), V + D);
                s.pop();
            }
        };
        function<void(int, int, int)> dfs_tarjan_2d = [&] (int x, int y, int df) {
            // printf("dfs_tarjan_2d(%d, %d, %d)\n", x, y, df);
            int z = tvid[x][y];
            dfn[z] = ++ dfn_total;
            low[z] = dfn[z];
            s.push(z);
            for (int d = 0; d < 4; d ++) {
                int nx = x + dx[d];
                int ny = y + dy[d];
                if (m[nx][ny] == 'w') {
                    int nz = tvid[nx][ny];
                    if (dfn[nz]) {
                        low[z] = low[z] > dfn[nz] ? dfn[nz] : low[z];
                    } else {
                        dfs_tarjan_2d(nx, ny, d);
                        low[z] = low[z] > low[nz] ? low[nz] : low[z];
                        if (low[nz] >= dfn[z]) {
                            // printf("new_dcc: z = %d, nz = %d\n", z, nz);
                            new_dcc(z);
                        }
                    }
                }
            }
        };
        R = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (m[i][j] == 'w' && !dfn[tvid[i][j]]) {
                    dfs_tarjan_2d(i, j, 4);
                    // printf("s.size() = %u, s.top() = %d\n", s.size(), s.top());
                    ro[++ R] = s.top();
                    s.pop();
                }
            }
        }
        // printf("s.size() = %u\n", s.size());
        static int siz[MAX_DCC_TV], son[MAX_DCC_TV];
        function<void(int, int)> dfs_tcp1 = [&] (int u, int fa) {
            fath[u] = fa;
            siz[u] = 1;
            son[u] = 0;
            depth[u] = depth[fa] + 1;
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (v != fa) {
                    dfs_tcp1(v, u);
                    siz[u] += siz[v];
                    son[u] = siz[son[u]] < siz[v] ? v : son[u];
                }
            }
        };
        function<void(int, int)> dfs_tcp2 = [&] (int u, int anc_) {
            anc[u] = anc_;
            if (son[u]) {
                dfs_tcp2(son[u], anc_);
            }
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (v != fath[u] && v != son[u]) {
                    dfs_tcp2(v, v);
                }
            }
        };
        TV = V + D;
        for (int i = 1; i <= R; i ++) {
            dfs_tcp1(ro[i], 0);
            dfs_tcp2(ro[i], ro[i]);
        }
    };
    create_dcc_tree();
    auto run_dijkstra = [&] () {
        auto check_accessible = [&] (int u, int v, int ter) {
            static auto get_lca = [&] (int u, int v) {
                while (anc[u] != anc[v]) {
                    if (depth[anc[u]] > depth[anc[v]]) {
                        u = fath[anc[u]];
                    } else {
                        v = fath[anc[v]];
                    }
                }
                if (anc[u] == 0 || anc[v] == 0) {
                    return 0;
                }
                return depth[u] < depth[v] ? u : v;
            };
            static auto get_dis = [&] (int u, int v) {
                int uv = get_lca(u, v);
                return uv ? depth[u] + depth[v] - 2 * depth[uv] : -1;
            };
            int duv = get_dis(u, v);
            if (duv == -1) {
                return false;
            }
            int dut = get_dis(u, ter);
            if (dut == -1) {
                return true;
            }
            int dvt = get_dis(v, ter);
            return duv != dut + dvt;
        };
        struct Edge {
            int y, z, next;
            Edge() : y(0), z(0), next(0) {}
        };
        int V = 0, E = 0;
        int st, en;
        static int mvid[MAX_N][MAX_N][4];
        static Edge e[MAX_DIJ_E];
        static int elast[MAX_DIJ_V];
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= M; y ++) {
                if (m[x][y] == 'w') {
                    for (int d = 0; d < 3; d ++) {
                        if (m[x + dx[d]][y + dy[d]] == 'w') {
                            mvid[x][y][d] = ++ V;
                        }
                    }
                }
            }
        }
        st = ++ V;
        en = ++ V;
        auto add_edge = [&] (int x, int y, int z) {
            e[++ E].y = y;
            e[E].z = z;
            e[E].next = elast[x];
            elast[x] = E;
        };
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= M; y ++) {
                if (m[x][y] == 'w') {
                    for (int d0 = 0; d0 < 3; d0 ++) {
                        int x0 = x + dx[d0];
                        int y0 = y + dy[d0];
                        if (m[x0][y0] == 'w') {
                            for (int d1 = d0 + 1; d1 < 3; d1 ++) {
                                int x1 = x + dx[d1];
                                int y1 = y + dy[d1];
                                if (m[x1][y1] == 'w') {
                                    if (check_accessible(tvid[x0][y0], tvid[x1][y1], tvid[x][y])) {
                                        add_edge(mvid[x][y][d0], mvid[x][y][d1], 0);
                                        add_edge(mvid[x][y][d1], mvid[x][y][d0], 0);
                                    }
                                }
                            }
                            int x2 = x - dx[d0];
                            int y2 = y - dy[d0];
                            if (m[x2][y2] == 'w') {
                                add_edge(mvid[x][y][d0], mvid[x2][y2][d0], 1);
                            }
                        }
                    }
                }
            }
        }
        for (int d = 0; d < 4; d ++) {
            int x = pb.first + dx[d];
            int y = pb.second + dy[d];
            if (m[x][y] == 'w') {
                if (check_accessible(tvid[pa.first][pa.second], tvid[x][y], tvid[pb.first][pb.second])) {
                    add_edge(st, mvid[pb.first][pb.second][d], 0);
                }
            }
            x = pc.first + dx[d];
            y = pc.second + dy[d];
            if (m[x][y] == 'w') {
                add_edge(mvid[pc.first][pc.second][d], en, 0);
            }
        }
        auto dijkstra = [&] () {
            static int dis[MAX_DIJ_V];
            static int h[MAX_DIJ_V], ph[MAX_DIJ_V];
            int h_n = V;
            auto heap_shift_up = [&] (int i) {
                int j = i >> 1;
                int t = h[i];
                while (j >= 1) {
                    if (dis[t] < dis[h[j]]) {
                        h[i] = h[j];
                        ph[h[i]] = i;
                        i = j;
                        j = i >> 1;
                    } else {
                        break;
                    }
                }
                h[i] = t;
                ph[h[i]] = i;
            };
            auto heap_shift_down = [&] (int i) {
                int j = i << 1;
                int t = h[i];
                while (j <= h_n) {
                    if (j < h_n && dis[h[j]] > dis[h[j + 1]]) {
                        j ++;
                    }
                    if (dis[t] > dis[h[j]]) {
                        h[i] = h[j];
                        ph[h[i]] = i;
                        i = j;
                        j = i << 1;
                    } else {
                        break;
                    }
                }
                h[i] = t;
                ph[h[i]] = i;
            };
            for (int i = 1; i <= V; i ++) {
                dis[i] = INF32;
                h[i] = i;
                ph[i] = i;
            }
            dis[st] = 0;
            heap_shift_up(ph[st]);
            while (h_n > 1) {
                int u = h[1];
                if (u == en) {
                    break;
                }
                h[1] = h[h_n];
                h[h_n] = 0;
                h_n --;
                ph[u] = 0;
                ph[h[1]] = 1;
                heap_shift_down(1);
                for (int j = elast[u]; j; j = e[j].next) {
                    int v = e[j].y;
                    if (dis[v] > dis[u] + e[j].z) {
                        dis[v] = dis[u] + e[j].z;
                        heap_shift_up(ph[v]);
                    }
                }
            }
            return dis[en];
        };
        int ans = dijkstra();
        if (ans == INF32) {
            printf("NIE\n");
        } else {
            printf("%d\n", ans);
        }
    };
    run_dijkstra();
    return 0;
}