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

    const int MAX_N0 = 2000000 + 5;
    const int MAX_N = 3000000 + 5;
    static int N, M;
    static int a0[MAX_N0];
    struct TreapNode {
        int key, size;
        int up, son[2];
    };
    static TreapNode node[MAX_N];
    static int total_node = 0;
    struct Treap {
        int root;
        Treap() : root(0) {}
        inline void update(int i) {
            node[i].size = 1 + node[node[i].son[0]].size + node[node[i].son[1]].size;
        }
        void build(int a[], int n) {
            sort(a + 1, a + 1 + n);
            n = unique(a + 1, a + 1 + n) - a - 1;
            total_node = n;
            stack<int> s;
            for (int i = 1; i <= n; i ++) {
                node[i].key = a0[i];
                node[i].up = rand();
                int j = 0;
                while (s.size() && node[s.top()].up < node[i].up) {
                    node[s.top()].son[1] = j;
                    node[s.top()].size += node[j].size;
                    j = s.top();
                    s.pop();
                }
                node[i].son[0] = j;
                node[i].size = 1 + node[j].size;
                s.push(i);
            }
            root = 0;
            while (s.size()) {
                node[s.top()].son[1] = root;
                node[s.top()].size += node[root].size;
                root = s.top();
                s.pop();
            }
        }
        bool find(int x) {
            int i = root;
            while (i) {
                if (node[i].key == x) {
                    return true;
                } else {
                    i = node[i].son[x > node[i].key];
                }
            }
            return false;
        }
        int find_kth(int k) {
            int i = root;
            while (i) {
                int sz = node[node[i].son[0]].size;
                if (k <= sz) {
                    i = node[i].son[0];
                } else if (k == sz + 1) {
                    return node[i].key;
                } else {
                    k -= sz + 1;
                    i = node[i].son[1];
                }
            }
            return 0;
        }
        void rotate(int &i, int c) {
            int j = node[i].son[c];
            node[i].son[c] = node[j].son[!c];
            node[j].son[!c] = i;
            node[j].size = node[i].size;
            update(i);
            i = j;
        }
        void _insert(int &i, int x) {
            if (!i) {
                i = ++ total_node;
                node[i].key = x;
                node[i].size = 1;
                node[i].up = rand();
            } else {
                int c = x > node[i].key;
                _insert(node[i].son[c], x);
                update(i);
                if (node[node[i].son[c]].up > node[i].up) {
                    rotate(i, c);
                }
            }
        }
        void insert(int x) {
            if (!find(x)) {
                _insert(root, x);
            }
        }
        int merge(int i, int j) {
            if (!i || !j) {
                return i | j;
            } else if (node[i].up > node[j].up) {
                node[i].son[1] = merge(node[i].son[1], j);
                update(i);
                return i;
            } else {
                node[j].son[0] = merge(i, node[j].son[0]);
                update(j);
                return j;
            }
        }
        void _erase(int &i, int x) {
            if (node[i].key == x) {
                i = merge(node[i].son[0], node[i].son[1]);
            } else {
                int c = x > node[i].key;
                _erase(node[i].son[c], x);
                update(i);
            }
        }
        void erase(int x) {
            if (find(x)) {
                _erase(root, x);
            }
        }
    };
    Treap tr;
    N = read_int();
    M = read_int();
    for (int i = 1; i <= N; i ++) {
        a0[i] = read_int();
    }
    tr.build(a0, N);
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int x = read_int();
        if (op == 1) {
            tr.insert(x);
        } else if (op == 2) {
            tr.erase(x);
        } else {
            printf("%d\n", tr.find_kth(x));
        }
    }
    return 0;
}