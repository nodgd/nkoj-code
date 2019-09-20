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
    const int MAX_M = 300000 + 5;
    const int MAX_A = 1000000 + 5;
    const int BS = 800;
    const int MAX_BN = (MAX_N - 1) / BS + 5;
    static int N, M, Q, Y;
    static int ay[MAX_N], ry[MAX_N];
    static int ey[MAX_M], enext[MAX_M], elast[MAX_N];
    static int qty[MAX_N], qx[MAX_N], qy[MAX_N], qans[MAX_N];
    static int dfn[MAX_N], low[MAX_N], dfi;
    static int fath[MAX_N], son[MAX_N], lid[MAX_N], rid[MAX_N];
    static int yy[MAX_N], yf[MAX_N], yb[2][MAX_BN], yc[2][MAX_N], yL, yR;
    static int E, ei[MAX_N], ebl[MAX_N], epr[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        ay[i] = read_int();
        ry[i] = ay[i];
    }
    sort(ry + 1, ry + 1 + N);
    Y = unique(ry + 1, ry + 1 + N) - ry;
    ry[Y] = MAX_A;
    for (int i = 1; i <= N; i ++) {
        ay[i] = lower_bound(ry + 1, ry + 1 + Y, ay[i]) - ry;
    }
    for (int i = 1, j = 1; i <= M; i ++) {
        auto addpath = [&] (int x, int y) {
            ey[j] = y;
            enext[j] = elast[x];
            elast[x] = j ++;
        };
        int x = read_int();
        int y = read_int();
        addpath(x, y);
        addpath(y, x);
    }
    Q = read_int();
    for (int i = 1; i <= Q; i ++) {
        qty[i] = read_int();
        qx[i] = read_int();
        qy[i] = read_int();
        qy[i] = upper_bound(ry + 1, ry + 1 + Y, qy[i]) - ry - 1;
    }
    function<void(int, int)> dfs_tarjan = [&] (int u, int fa) {
        dfn[u] = ++ dfi;
        low[u] = dfi;
        fath[u] = fa;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                if (dfn[v]) {
                    low[u] = low[u] > dfn[v] ? dfn[v] : low[u];
                } else {
                    dfs_tarjan(v, u);
                    low[u] = low[u] > low[v] ? low[v] : low[u];
                    son[u] = low[v] < dfn[u] ? v : son[u];
                }
            }
        }
    };
    function<void(int)> dfs_tree = [&] (int u) {
        if (son[u]) {
            dfs_tree(son[u]);
        }
        lid[u] = ++ dfi;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (!lid[v] && fath[v] == u && v != son[u]) {
                dfs_tree(v);
            }
        }
        rid[u] = dfi;
    };
    dfi = 0;
    dfs_tarjan(1, 0);
    dfi = 0;
    dfs_tree(1);
    for (int i = 1; i <= N; i ++) {
        yy[lid[i]] = ay[i];
    }
    E = 0;
    for (int i = 1; i <= Q; i ++) {
        int u = qx[i];
        if (lid[u] == rid[u]) {
            qans[i] = qty[i] && ay[u] <= qy[i];
        } else {
            ei[++ E] = i;
            ebl[i] = (lid[u] - 1) / BS;
            epr[i] = rid[u];
        }
    }
    sort(ei + 1, ei + 1 + E, [&] (int i, int j) {
        if (ebl[i] != ebl[j]) {
            return ebl[i] < ebl[j];
        } else if (ebl[i] & 1) {
            return epr[i] > epr[j];
        } else {
            return epr[i] < epr[j];
        }
    });
    yL = 1;
    yR = 0;
    for (int i = 1; i <= E; i ++) {
        auto modify = [&] (int pos, int delta) {
            int y = yy[pos];
            int &f = yf[y];
            if (f) {
                yb[f & 1][(y - 1) / BS] --;
                yc[f & 1][y] --;
            }
            f += delta;
            if (f) {
                yb[f & 1][(y - 1) / BS] ++;
                yc[f & 1][y] ++;
            }
        };
        auto query = [&] (int ty, int y) {
            int res = 0;
            auto b = yb[ty];
            auto c = yc[ty];
            int k = (y - 1) / BS;
            for (int j = 0; j < k; j ++) {
                res += b[j];
            }
            for (int j = k * BS + 1; j <= y; j ++) {
                res += c[j];
            }
            return res;
        };
        int j = ei[i];
        int el = lid[qx[j]];
        int er = rid[qx[j]];
        while (yR < er) {
            modify(++yR, 1);
        }
        while (yL > el) {
            modify(--yL, 1);
        }
        while (yR > er) {
            modify(yR --, -1);
        }
        while (yL < el) {
            modify(yL ++, -1);
        }
        qans[j] = query(qty[j], qy[j]);
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qans[i]);
    }
    return 0;
}