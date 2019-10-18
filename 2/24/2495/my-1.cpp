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
    const int MAX_M = 500000 + 5;
    const int MAX_LG = 18;
    const int INF = 999999999;
    static int N, M, Q, LG;
    static tuple<int,int,int> edge[MAX_M];
    static int fath[MAX_N], depth[MAX_N];
    static int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    static int f[MAX_N][MAX_LG], fm[MAX_N][MAX_LG];
    N = read_int();
    M = read_int();
    for (int i = 1; i <= M; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        edge[i] = make_tuple(-z, x, y);
    }
    sort(edge + 1, edge + 1 + M);
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    function<int(int)> get_fath = [&] (int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };
    for (int i = 1, cnt = 0, j = 1; i <= M && cnt < N - 1; i ++) {
        int x = get<1>(edge[i]);
        int y = get<2>(edge[i]);
        int z = -get<0>(edge[i]);
        int fx = get_fath(x);
        int fy = get_fath(y);
        if (fx != fy) {
            ey[j] = y;
            ez[j] = z;
            enext[j] = elast[x];
            elast[x] = j ++;
            ey[j] = x;
            ez[j] = z;
            enext[j] = elast[y];
            elast[y] = j ++;
            fath[fx] = fy;
            cnt ++;
        }
    }
    function<void(int)> dfs = [&] (int u) {
        depth[u] = depth[f[u][0]] + 1;
        for (int j = 1; ; j ++) {
            int v = f[u][j - 1];
            f[u][j] = f[v][j - 1];
            fm[u][j] = min(fm[u][j - 1], fm[v][j - 1]);
            if (!f[u][j]) {
                LG = LG < j - 1 ? j - 1 : LG;
                break;
            }
        }
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (!depth[v]) {
                f[v][0] = u;
                fm[v][0] = ez[j];
                dfs(v);
            }
        }
    };
    for (int i = 1; i <= N; i ++) {
        if (!depth[i]) {
            f[i][0] = 0;
            fm[i][0] = -1;
            dfs(i);
        }
    }
    Q = read_int();
    auto query = [&] (int u, int v) {
        int res = INF;
        if (depth[u] < depth[v]) {
            swap(u, v);
        }
        for (int j = LG; j >= 0; j --) {
            if (depth[f[u][j]] >= depth[v]) {
                res = min(res, fm[u][j]);
                u = f[u][j];
            }
        }
        if (u == v) {
            return res;
        }
        for (int j = LG; j >= 0; j --) {
            if (f[u][j] != f[v][j]) {
                res = min(res, fm[u][j]);
                res = min(res, fm[v][j]);
                u = f[u][j];
                v = f[v][j];
            }
        }
        if (f[u][0] == 0) {
            return -1;
        } else {
            res = min(res, fm[u][0]);
            res = min(res, fm[v][0]);
            return res;
        }
    };
    for (int i = 1; i <= Q; i ++) {
        int u = read_int();
        int v = read_int();
        int w = query(u, v);
        printf("%d\n", w);
    }
    return 0;
}