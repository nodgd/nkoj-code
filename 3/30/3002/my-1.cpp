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
    static int N, Q, qn;
    static int enext[MAX_N], elast[MAX_N];
    static int fath[MAX_N], depth[MAX_N], size[MAX_N];
    static int anc[MAX_N], son[MAX_N], lid[MAX_N], total_id;
    static i64 qans[MAX_N], c[MAX_N][2];
    struct Query {
        int k, r, i;
        inline bool operator < (const Query &q) const {
            return r < q.r;
        }
    };
    static Query q[MAX_N << 1];
    N = read_int();
    Q = read_int();
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        enext[i] = elast[fa];
        elast[fa] = i;
    }
    function<void(int, int)> dfs_tcp_1 = [&] (int u, int fa) {
        fath[u] = fa;
        depth[u] = depth[fa] + 1;
        size[u] = 1;
        for (int v = elast[u]; v; v = enext[v]) {
            dfs_tcp_1(v, u);
            size[u] += size[v];
            if (size[son[u]] < size[v]) {
                son[u] = v;
            }
        }
    };
    function<void(int, int)> dfs_tcp_2 = [&] (int u, int anc_) {
        anc[u] = anc_;
        lid[u] = ++ total_id;
        if (son[u]) {
            dfs_tcp_2(son[u], anc_);
        }
        for (int v = elast[u]; v; v = enext[v]) {
            if (v != son[u]) {
                dfs_tcp_2(v, v);
            }
        }
    };
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    for (int i = 1, j = 0; i <= Q; i ++) {
        int l = read_int();
        int r = read_int();
        int k = read_int();
        q[++ j].i = i;
        q[j].k = k;
        q[j].r = r;
        if (l > 1) {
            q[++ j].i = -i;
            q[j].k = k;
            q[j].r = l - 1;
        }
        qn = j;
    }
    sort(q + 1, q + 1 + qn);
    auto bit_modify = [&] (int l, int r, int v) {
        int vv = v * (r + 1);
        for (int j = r + 1; j <= N; j += j & -j) {
            c[j][0] -= v;
            c[j][1] -= vv;
        }
        vv = v * l;
        for (int j = l; j <= N; j += j & -j) {
            c[j][0] += v;
            c[j][1] += vv;
        }
    };
    auto bit_query = [&] (int l, int r) {
        i64 res = 0, tmp = 0;
        for (int j = r; j >= 1; j -= j & -j) {
            tmp += c[j][0];
            res -= c[j][1];
        }
        res += tmp * (r + 1);
        tmp = 0;
        for (int j = l - 1; j >= 1; j -= j & -j) {
            tmp += c[j][0];
            res += c[j][1];
        }
        res -= tmp * l;
        return res;
    };
    auto tcp_modity = [&] (int u) {
        while (u) {
            int v = anc[u];
            bit_modify(lid[v], lid[u], 1);
            u = fath[v];
        }
    };
    auto tcp_query = [&] (int u) {
        i64 res = 0;
        while (u) {
            int v = anc[u];
            res += bit_query(lid[v], lid[u]);
            u = fath[v];
        }
        return res;
    };
    for (int r = 1, k = 1; r <= N; r ++) {
        tcp_modity(r);
        for (; k <= qn && q[k].r == r; k ++) {
            i64 res = tcp_query(q[k].k);
            int i = q[k].i;
            qans[i > 0 ? i : -i] += i > 0 ? res : -res;
        }
    }
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", qans[i]);
    }
    return 0;
}