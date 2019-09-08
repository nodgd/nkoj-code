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
    typedef pair<int, int> Pii;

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
        while (!_R_read_eof && ch <= ' ') {
            ch = read_char();
        }
        if (_R_read_eof) {
            return;
        }
        while (ch > ' ' || (ch == ' ' && accept_space)) {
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

    const int MAX_N = 100 + 5;
    const int MAX_V = 40000 + 5;
    const int MAX_E = 160000 + 5;
    const int INF32 = 999999999;
    int N, M;
    static char m[MAX_N][MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        read_string(m[i] + 1);
    }
    Pii p_start, p_block_st, p_block_en;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (m[i][j] == 'M') {
                p_start = make_pair(i, j);
                m[i][j] = 'w';
            } else if (m[i][j] == 'P') {
                p_block_st = make_pair(i, j);
                m[i][j] = 'w';
            } else if (m[i][j] == 'K') {
                p_block_en = make_pair(i, j);
                m[i][j] = 'w';
            }
        }
    }
    int V = 0, E = 0;
    int dx[4] = {-1, 1, 0, 0}, dy[4] = {0, 0, -1, 1};
    static int vid[MAX_N][MAX_N][4], elast[MAX_V];
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (m[i][j] == 'w') {
                for (int d = 0; d < 4; d ++) {
                    if (m[i + dx[d]][j + dy[d]] == 'w') {
                        vid[i][j][d] = ++ V;
                    }
                }
            }
        }
    }
    struct Edge {
        int y, z, next;
    };
    Edge e[MAX_E];
    auto add_edge = [&] (int x, int y, int z) {
        e[++ E].y = y;
        e[E].z = z;
        e[E].next = elast[x];
        elast[x] = E;
    };
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (m[i][j] == 'w') {
                for (int d = 0; d < 4; d ++) {
                    if (m[i + dx[d]][j + dy[d]] == 'w' && m[i - dx[d]][j - dy[d]] == 'w') {
                        // printf("i = %d, j = %d, d = %d\n", i, j, d);
                        add_edge(vid[i][j][d], vid[i - dx[d]][j - dy[d]][d], 1);
                    }
                }
            }
        }
    }
    // printf("flag1\n");
    auto bfs_check = [&] (Pii p_block, Pii p_st, Pii p_en) {
        if (p_st == p_en) {
            return true;
        }
        static int vis_flag, vis[MAX_N][MAX_N];
        vis_flag ++;
        m[p_block.first][p_block.second] = 'S';
        queue<Pii> q;
        q.push(p_st);
        while (!q.empty()) {
            auto u = q.front();
            q.pop();
            for (int i = 0; i < 4; i ++) {
                auto v = make_pair(u.first + dx[i], u.second + dy[i]);
                if (m[v.first][v.second] == 'w' && vis[v.first][v.second] != vis_flag) {
                    if (v == p_en) {
                        m[p_block.first][p_block.second] = 'w';
                        return true;
                    }
                    vis[v.first][v.second] = vis_flag;
                    q.push(v);
                }
            }
        }
        m[p_block.first][p_block.second] = 'w';
        return false;
    };
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            if (m[i][j] == 'w') {
                auto u = make_pair(i, j);
                for (int d1 = 0; d1 < 4; d1 ++) {
                    if (m[i + dx[d1]][j + dy[d1]] == 'w') {
                        auto v = make_pair(i + dx[d1], j + dy[d1]);
                        for (int d2 = d1 + 1; d2 < 4; d2 ++) {
                            if (m[i + dx[d2]][j + dy[d2]] == 'w') {
                                auto w = make_pair(i + dx[d2], j + dy[d2]);
                                if (bfs_check(u, v, w)) {
                                    add_edge(vid[i][j][d1], vid[i][j][d2], 0);
                                    add_edge(vid[i][j][d2], vid[i][j][d1], 0);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    // printf("flag2\n");
    int v_st = ++ V, v_en = ++ V;
    // printf("p_start = (%d, %d)\n", p_start.first, p_start.second);
    // printf("p_block_st = (%d, %d)\n", p_block_st.first, p_block_st.second);
    // printf("p_block_en = (%d, %d)\n", p_block_en.first, p_block_en.second);
    for (int d = 0; d < 4; d ++) {
        auto v = make_pair(p_block_st.first + dx[d], p_block_st.second + dy[d]);
        if (m[v.first][v.second] == 'w') {
            if (bfs_check(p_block_st, p_start, v)) {
                // printf("v_st d = %d\n", d);
                add_edge(v_st, vid[p_block_st.first][p_block_st.second][d], 0);
            }
        }
    }
    for (int d = 0; d < 4; d ++) {
        auto v = make_pair(p_block_en.first + dx[d], p_block_en.second + dy[d]);
        if (m[v.first][v.second] == 'w') {
            add_edge(vid[p_block_en.first][p_block_en.second][d], v_en, 0);
        }
    }
    // printf("flag3 V = %d, E = %d\n", V, E);
    auto dijkstra = [&] (int st, int en) {
        static int dis[MAX_V];
        static int h[MAX_V], ph[MAX_V];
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
            // printf("u = %d elast[u] = %d\n", u, elast[u]);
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
                    // printf("u = %d, v = %d\n", u, v);
                    dis[v] = dis[u] + e[j].z;
                    heap_shift_up(ph[v]);
                }
            }
        }
        return dis[en];
    };
    int ans = dijkstra(v_st, v_en);
    if (ans == INF32) {
        printf("NIE\n");
    } else {
        printf("%d\n", ans);
    }
    return 0;
}