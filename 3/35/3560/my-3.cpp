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
    static int N, M;
    static int ey[MAX_N << 1], ez[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
    static int dis[MAX_N], fath[MAX_N], disf[MAX_N], top[MAX_N];
    static int pa[MAX_N], pb[MAX_N], pd[MAX_N];
    static int py[MAX_N << 1], pnext[MAX_N << 1], plast[MAX_N];
    static int nid[MAX_N], uid[MAX_N], K, ev[MAX_N];
    static int el[MAX_N], er[MAX_N];
    N = read_int();
    M = read_int();
    for (int i = 1, j = 1; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        int z = read_int();
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    for (int i = 1, j = 2; i <= M; i ++) {
        pa[i] = read_int();
        pb[i] = read_int();
        py[j] = pb[i];
        pnext[j] = plast[pa[i]];
        plast[pa[i]] = j ++;
        py[j] = pa[i];
        pnext[j] = plast[pb[i]];
        plast[pb[i]] = j ++;
    }
    function<int(int)> get_fath = [&] (int u)  {
        return fath[u] == u ? u : fath[u] = get_fath(fath[u]);
    };
    function<void(int, int)> dfs_tarjan = [&] (int u, int fa) {
        fath[u] = u;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dis[v] = dis[u] + ez[j];
                dfs_tarjan(v, u);
                fath[v] = u;
            }
        }
        for (int j = plast[u]; j; j = pnext[j]) {
            int v = py[j];
            if (fath[v]) {
                int t = get_fath(v);
                pd[j >> 1] = dis[v] + dis[u] - dis[t] * 2;
            }
        }
    };
    dfs_tarjan(1, 0);
    function<void(int, int)> dfs_dis = [&] (int u, int fa) {
        fath[u] = fa;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                disf[v] = ez[j];
                dfs_dis(v, u);
            }
        }
    };
    function<void(int, int)> dfs_block = [&] (int u, int fa) {
        top[u] = top[fa];
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa && !nid[v]) {
                dfs_block(v, u);
            }
        }
    };
    function<void()> init_segment = [&] () {
        int k = 1;
        for (int i = 2; i <= N; i ++) {
            if (pd[k] < pd[i]) {
                k = i;
            }
        }
        swap(pa[1], pa[k]);
        swap(pb[1], pb[k]);
        swap(pd[1], pd[k]);
        int A = pa[1], B = pb[1];
        dfs_dis(A, 0);
        K = 0;
        for (int u = B; u; u = fath[u]) {
            nid[u] = ++ K;
            uid[K] = u;
            ev[K + 1] = disf[u];
        }
        for (int i = 1; i <= K; i ++) {
            int u = uid[i];
            top[u] = i;
            dfs_block(u, u);
        }
    };
    init_segment();
    function<void()> solve_max_path = [&] () {
        for (int i = 1; i <= M; i ++) {
            int u = top[pa[i]];
            int v = top[pb[i]];
            if (u > v) {
                swap(u, v);
            }
            el[u] = max(el[u], pd[i]);
            er[v + 1] = max(er[v + 1], pd[i]);
        }
        for (int i = 1; i <= K; i ++) {
            er[i] = max(er[i], er[i - 1]);
        }
        for (int i = K; i >= 1; i --) {
            el[i] = max(el[i], el[i + 1]);
        }
        int ans = 999999999, d0 = pd[1];
        for (int i = 2; i <= K; i ++) {
            int tmp = max(d0 - ev[i], max(el[i], er[i]));
            ans = min(ans, tmp);
        }
        ans = d0 == 0 ? 0 : ans;
        printf("%d\n", ans);
    };
    solve_max_path();
    return 0;
}