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

    const int MAX_N = 200000 + 5;
    static int N;
    static int pos[MAX_N], tim[MAX_N];
    struct TreapNode {
        int pos, tim;
        int max, lazy;
        int up, son[2];
    };
    static TreapNode node[MAX_N];
    struct Treap {
        int root;
        Treap() : root(0) {}
        void push_down(int i) {
            int ls = node[i].son[0];
            int rs = node[i].son[1];
            int lz = node[i].lazy;
            node[ls].max -= lz;
            node[ls].lazy += lz;
            node[rs].max -= lz;
            node[rs].lazy += lz;
            node[i].lazy = 0;
        }
        void update(int i) {
            node[i].max = max(node[i].tim - node[i].pos, max(node[node[i].son[0]].max, node[node[i].son[1]].max));
        }
        int cmp_node(int i, int j) {
            return node[i].pos < node[j].pos || (node[i].pos == node[j].pos && i < j);
        }
        void rotate(int &i, int d) {
            int j = node[i].son[!d];
            node[i].son[!d] = node[j].son[d];
            node[j].son[d] = i;
            node[j].max = node[i].max;
            update(i);
            i = j;
        }
        void _insert(int &i, int k) {
            if (i == 0) {
                i = k;
                node[i].max = node[i].tim - node[i].pos;
                node[i].lazy = 0;
                node[i].up = rand() << 15 ^ rand();
                return;
            }
            if (node[i].lazy) {
                push_down(i);
            }
            int c = cmp_node(i, k);
            _insert(node[i].son[c]);
            update(i);
            if (node[i].up < node[node[i].son[c]].up) {
                rotate(i, c);
            }
        }
        void insert(int i, int p, int t) {
            node[i].pos = p;
            node[i].tim = t;
            _insert(root, i);
        }
        int query(int ql, int qr) {
            int 
        }
    };
    Treap tr;
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        pos[i] = read_int();
        tim[i] = read_int();
    }
    tr.insert(N + 1, 0, 0);
    for (int i = N; i >= 1; i --) {
        ans[i] = tr.query(-N, pos[i]) + pos[i] + tim[i];
        tr.insert(i, pos[i], ans[i]);
        tr.modify(-N, pos[i], -1);
    }




    return 0;
}