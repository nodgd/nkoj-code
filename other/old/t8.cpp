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
    const int MAX_T = 4000000 + 5;
    static int N, M, Q, K;
    static pair<int, int> q[MAX_N];
    static pair<int, int> a[MAX_N << 1];
    static int root[MAX_N], tot_node;
    struct SegmentNode {
        int son[2], count;
    };
    static SegmentNode node[MAX_T];
    N = read_int();
    M = read_int();
    Q = read_int();
    for (tot_node = 1; tot_node < N * 2; tot_node <<= 1);
    for (int i = 1, j = 1; i <= M; i ++) {
        a[j].first = read_int();
        a[j].second = read_int();
        a[j + 1].first = a[j].second;
        a[j + 1].second = a[j].first;
        j += 2;
    }
    sort(a + 1, a + 1 + M + M);
    function<void(int&, int, int, int)> segment_add = [&] (int &i, int l, int r, int pos) {
        int j = ++ tot_node;
        node[j] = node[i];
        node[j].count ++;
        if (l == r) {
            return;
        }
        int mid = l + r >> 1;
        segment_add(node[i].son[pos > mid], l, mid, pos);
        i = j;
    };
    function<int(int, int, int, int, int, int, int)> segment_query_copy = [&] (int i, int l, int r, int i0, int i1, int ql, int qr) {
        node[i].count += node[i1].count - node[
        int c = node[j].count - node[i].count;
        if (c == 0 || (ql <= l && r <= qr)) {
            return c;
        }
        int mid = l + r >> 1, res = 0;
        if (ql <= mid) {
            res += segment_query(node[i].son[0], node[j].son[0], l, mid, ql, qr);
        }
        if (mid < qr) {
            res += segment_query(node[i].son[1], node[j].son[1], mid + 1, r, ql, qr);
        }
        return res;
    };
    for (int i = 1, j = 1; i <= N; i ++) {
        root[i] = root[i - 1];
        for (; j <= M && a[j].first == i; j ++) {
            segment_add(root[i], 1, N, a[j].second);
        }
    }
    for (int i = 1; i <= Q; i ++) {
        K = read_int();
        for (int j = 1; j <= K; j ++) {
            q[j].first = read_int();
            q[j].second = read_int();
        }
        sort(q + 1, q + 1 + K);
        int K_ = 0;
        for (int j = 1; j <= K; j ++) {
            if (K_ >= 1 && q[j].first <= q[K_].second + 1) {
                q[K_].second = max(q[K_].second, q[j].second);
            } else {
                q[++ K_] = q[j];
            }
        }
        K = K_;
        int L = q[1].first;
        int R = q[K].second;
        for (int j = 1; j <= K; j ++) {
            int ql = q[j].first;
            int qr = q[j].second;
            segment_query_copy(1, 1, N, root[L - 1], root[R], ql, qr);
        }


    }
    return 0;
}