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
    const int MAX_DCC_ME = 80000 + 5;
    static int N, M;
    static char m[MAX_N][MAX_N];
    static int dx[4] = {0, -1, 0, 1}, dy[4] = {1, 0, -1, 0};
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
    struct Edge {
        int y, next;
        Edge() : y(0), next(0) {}
    };
    auto create_dcc_tree = [&] () {
        int V = 0;
        static int mvid[MAX_N][MAX_N];
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (m[i][j] == 'w') {
                    mvid[i][j] = ++ V;
                }
            }
        }
        int E = 1;
        static Edge e[MAX_DCC_ME];
        static int elast[MAX_DCC];
        auto add_edge = [&] (int u, int v) {
            e[++ E].y = v;
            e[E].next = elast[u];
            e[++ E].y = u;
            e[E].next = elast[v];
        };
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (m[i][j] == 'w') {
                    for (int k = 0; k < 4; k ++) {
                        int ii = i + dx[k];
                        int jj = j + dy[k];
                        if (m[ii][jj] == 'w') {
                            add_edge(mvid[i][j], mvid[ii][jj]);
                        }
                    }
                }
            }
        }
        int dfn_total = 0, dcc_total = 0;
        static int dfn[MAX_DCC], low[MAX_DCC];
        stack<int> s;
        function<void(int, int)> dfs_tarjan = [&] (int u, int jfa) {
            dfn[u] = ++ dfn_total;
            low[u] = dfn[u];
            for (int j = elast[u]; j; j = e[j].next) {
                if (j != (jfa ^ 1)) {
                    int v = e[j].y;
                    if (dfn[v] == 0) {
                        s.push(j);
                        dfs_tarjan(v, jfa);
                        low[u] = min(low[u], low[v]);
                    } else if(dfn[v] < dfv[u]) {
                        low[u] = min(low[u], dfn[v]);
                    }
                }
            }
            if (dfn[u] == low[u] && !s.empty()) {
                dcc_total ++;
                add_tree_edge(u, V + dcc_total);
                while (!s.empty() && s.top() != jfa) {
                    add_tree_edge(e[s.top()].y, V + dcc_total);
                    s.pop();
                }
            }   
        };
        dfs_tarjan(1, 0);

    };
    
    






    return 0;
}