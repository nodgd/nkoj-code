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
    const int MAX_M = 262144 + 5;
    const int INF32 = 999999999;
    static int N, Q;
    struct Matrix {
        int a, b, c, d;
        Matrix(int a_, int b_, int c_, int d_) : a(a_), b(b_), c(c_), d(d_) {
        }
        inline void reset() {
            a = 0;
            b = -INF32;
            c = 0;
            d = -INF32;
        }
        inline void multi(const Matrix &m) {
            int aa = max(a + m.a, -INF32);
            int bb = max(max(b + m.a, m.b), -INF32);
            int cc = max(max(c, a + m.c), -INF32);
            int dd = max(max(max(d, m.d), b + m.c), -INF32);
            a = aa;
            b = bb;
            c = cc;
            d = dd;
        }
    };
    struct SegmentNode {
        bool lazy;
        Matrix mat;
        SegmentNode() :mat(0, -INF32, 0, -INF32), lazy(0) {
        }
    };
    static SegmentNode node[MAX_M];
    N = read_int();
    Q = read_int();
    auto segment_pushdown = [&] (int i, int l, int r) {
        int ls = i << 1, rs = i << 1 | 1;
        node[ls].mat.multi(node[i].mat);
        node[ls].lazy = true;
        node[rs].mat.multi(node[i].mat);
        node[rs].lazy = true;
        node[i].mat.reset();
        node[i].lazy = false;
    };
    function<void(int,int,int,int,int,const Matrix&)> segment_modify = [&] (int i, int l, int r, int ml, int mr, const Matrix &mat) {
        if (ml <= l && r <= mr) {
            node[i].mat.multi(mat);
            node[i].lazy = true;
            return;
        }
        if (node[i].lazy) {
            segment_pushdown(i, l, r);
        }
        int mid = l + r >> 1;
        if (ml <= mid) {
            segment_modify(i << 1, l, mid, ml, mr, mat);
        }
        if (mid + 1 <= mr) {
            segment_modify(i << 1 | 1, mid + 1, r, ml, mr, mat);
        }
    };
    function<void(int,int,int)> segment_print = [&] (int i, int l, int r) {
        if (l == r) {
            int res = max(node[i].mat.c, node[i].mat.d);
            printf("%d%c", res, l < N ? ' ' : '\n');
            return;
        }
        if (node[i].lazy) {
            segment_pushdown(i, l, r);
        }
        int mid = l + r >> 1;
        segment_print(i << 1, l, mid);
        segment_print(i << 1 | 1, mid + 1, r);
    };
    for (int i = 1; i <= Q; i ++) {
        int op = read_int();
        int l = read_int();
        int r = read_int();
        if (op == 1) {
            int v = read_int();
            Matrix mat(v, -INF32, v, -INF32);
            segment_modify(1, 1, N, l, r, mat);
        } else {
            Matrix mat(-INF32, 0, -INF32, 0);
            segment_modify(1, 1, N, l, r, mat);
        }
    }
    segment_print(1, 1, N);
    return 0;
}