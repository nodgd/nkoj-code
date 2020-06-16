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
    const int MAX_M = 200000 + 5;
    const int MAX_ST = 524288 + 5;
    const i64 INF64 = 2333444333444333444ll;
    static int N, Q;
    static int ey[MAX_M], enext[MAX_M], elast[MAX_N];
    static i64 W, ez[MAX_M], dis[MAX_N], last_ans;
    static int lid[MAX_N], rid[MAX_N], vr[MAX_M], M;
    struct SegmentNode {
        i64 lazy;
        i64 L, M, LM, MR, LMR;
    };
    static SegmentNode node[MAX_ST];
    N = read_int();
    Q = read_int();
    W = read_int64();
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        i64 z = read_int64();
        ey[j] = y;
        ez[j] = z;
        enext[j] = elast[x];
        elast[x] = j ++;
        ey[j] = x;
        ez[j] = z;
        enext[j] = elast[y];
        elast[y] = j ++;
    }
    function<void(int, int)> dfs = [&] (int u, int fa) {
        vr[++ M] = u;
        lid[u] = M;
        rid[u] = M;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dis[v] = dis[u] + ez[j];
                dfs(v, u);
                vr[++ M] = u;
                rid[u] = M;
            }
        }
    };
    dfs(1, 0);
    function<i64(i64, i64, i64)> max3 = [&] (i64 a, i64 b, i64 c) {
        a = a < b ? b : a;
        a = a < c ? c : a;
        return a;
    };
    function<i64(i64, i64, i64, i64)> max4 = [&] (i64 a, i64 b, i64 c, i64 d) {
        a = a < b ? b : a;
        a = a < c ? c : a;
        a = a < d ? d : a;
        return a;
    };
    function<void(int, int, int)> segment_update = [&] (int i, int l, int r) {
        int ls = i << 1, rs = i << 1 | 1;
        node[i].L = max(node[ls].L, node[rs].L);
        node[i].M = max(node[ls].M, node[rs].M);
        node[i].LM = max3(node[ls].LM, node[rs].LM, node[ls].L + node[rs].M);
        node[i].MR = max3(node[ls].MR, node[rs].MR, node[ls].M + node[rs].L);
        node[i].LMR = max4(node[ls].LMR, node[rs].LMR, node[ls].LM + node[rs].L, node[ls].L + node[rs].MR);
    };
    function<void(int, int, int)> segment_pushdown = [&] (int i, int l, int r) {
        int ls = i << 1, rs = i << 1 | 1;
        i64 v = node[i].lazy;
        node[i].lazy = 0;
        node[ls].lazy += v;
        node[ls].L += v;
        node[ls].M -= v + v;
        node[ls].LM -= v;
        node[ls].MR -= v;
        node[rs].lazy += v;
        node[rs].L += v;
        node[rs].M -= v + v;
        node[rs].LM -= v;
        node[rs].MR -= v;
    };
    function<void(int, int, int)> segment_build = [&] (int i, int l, int r) {
        if (l == r) {
            i64 t = dis[vr[l]];
            node[i].L = t;
            node[i].M = -t - t;
            node[i].LM = -INF64;
            node[i].MR = -INF64;
            node[i].LMR = -INF64;
        } else {
            int m = l + r >> 1;
            segment_build(i << 1, l, m);
            segment_build(i << 1 | 1, m + 1, r);
            segment_update(i, l, r);
        }
    };
    function<void(int, int, int, int, int, i64)> segment_modify = [&] (int i, int l, int r, int ml, int mr, i64 mv) {
        if (ml <= l && r <= mr) {
            node[i].lazy += mv;
            node[i].L += mv;
            node[i].M -= mv + mv;
            node[i].LM -= mv;
            node[i].MR -= mv;
            return;
        }
        if (node[i].lazy) {
            segment_pushdown(i, l, r);
        }
        int m = l + r >> 1;
        if (ml <= m) {
            segment_modify(i << 1, l, m, ml, mr, mv);
        }
        if (m + 1 <= mr) {
            segment_modify(i << 1 | 1, m + 1, r, ml, mr, mv);
        }
        segment_update(i, l, r);
    };
    segment_build(1, 1, M);
    for (int i = 1; i <= Q; i ++) {
        int d = read_int();
        i64 e = read_int64();
        d = (d + last_ans) % (N - 1) + 1;
        e = (e + last_ans) % W;
        int u = ey[d << 1], v = ey[d << 1 | 1];
        if (lid[u] > lid[v]) {
            swap(u, v);
        }
        segment_modify(1, 1, M, lid[v], rid[v], e - ez[d << 1]);
        ez[d << 1] = e;
        ez[d << 1 | 1] = e;
        last_ans = max(node[1].LMR, node[1].L);
        printf("%lld\n", last_ans);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}