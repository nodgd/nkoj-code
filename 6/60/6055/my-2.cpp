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
    static int qty[MAX_N], qx[MAX_N], qy[MAX_N], qans[MAX_N], qnext[MAX_N], qlast[MAX_N];
    static int dfn[MAX_N], low[MAX_N], dfi;
    static int fath[MAX_N], son[MAX_N], lid[MAX_N], rid[MAX_N], ahead[MAX_N];
    struct TreapNode {
        int ls, rs, up;
        int y, yc, cnt[2];
        void reset() {
            ls = 0;
            rs = 0;
            cnt[0] = 0;
            cnt[1] = 0;
        }
    };
    static TreapNode node[MAX_N];
    struct Treap {
        int root;
        int size() {
            return root ? node[root].cnt[0] + node[root].cnt[1] : 0;
        }
        void swap(Treap &t) {
            std::swap(root, t.root);
        }
        void update(int i) {
            int yc = node[i].yc;
            int ls = node[i].ls;
            int rs = node[i].rs;
            node[i].cnt[0] = node[ls].cnt[0] + node[rs].cnt[0] + (~yc & 1);
            node[i].cnt[1] = node[ls].cnt[1] + node[rs].cnt[1] + (yc & 1);
        }
        void __right_rotate(int &i) {
            int j = node[i].ls;
            node[i].ls = node[j].rs;
            node[j].rs = i;
            update(i);
            i = j;
        }
        void __left_rotate(int &i) {
            int j = node[i].rs;
            node[i].rs = node[j].ls;
            node[j].ls = i;
            update(i);
            i = j;
        }
        void __add_or_insert(int j, int &i) {
            if (i == 0) {
                i = j;
            } else if (node[i].y == node[j].y) {
                node[i].yc += node[j].yc;
            } else if (node[i].y > node[j].y) {
                __add_or_insert(j, node[i].ls);
                if (node[node[i].ls].up > node[i].up) {
                    __right_rotate(i);
                }
            } else {
                __add_or_insert(j, node[i].rs);
                if (node[node[i].rs].up > node[i].up) {
                    __left_rotate(i);
                }
            }
            update(i);
        }
        void add_or_insert(int j) {
            __add_or_insert(j, root);
        }
        int query(int ty, int y) {
            int i = root, res = 0;
            while (i) {
                if (y < node[i].y) {
                    i = node[i].ls;
                } else {
                    res += node[node[i].ls].cnt[ty] + ((node[i].yc & 1) == ty);
                    if (y == node[i].y) {
                        break;
                    } else {
                        i = node[i].rs;
                    }
                }
            }
            return res;
        }
    };
    static Treap tr[MAX_N];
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
        qnext[i] = qlast[qx[i]];
        qlast[qx[i]] = i;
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
    auto get_ahead = [&] (int i) {
        int k = i;
        while (ahead[k] != k) {
            k = ahead[k];
        }
        while (i != k) {
            int j = ahead[i];
            ahead[i] = k;
            i = j;
        }
        return k;
    };
    auto merge_solve = [&] (int u) {
        int l = lid[u], r = rid[u];
        node[l].y = ay[u];
        node[l].yc = 1;
        node[l].cnt[1] = 1;
        node[l].up = rand() << 15 ^ rand();
        tr[l].root = l;
        ahead[l] = l;
        if (qlast[u] == 0) {
            return;
        }
        static int ro[MAX_N], R;
        R = 0;
        for (int k = l; ; k = get_ahead(k + 1)) {
            ro[++ R] = k;
            if (k == r) {
                break;
            }
            ahead[k] = r;
        }
        sort(ro + 1, ro + 1 + R, [&] (int i, int j) {
            return tr[i].size() < tr[j].size();
        });
        Treap &t = tr[ro[R]];
        for (int i = 1; i < R; i ++) {
            Treap &tt = tr[ro[i]];
            queue<int> q;
            q.push(tt.root);
            tt.root = 0;
            while (!q.empty()) {
                int i = q.front();
                q.pop();
                if (node[i].ls) {
                    q.push(node[i].ls);
                }
                if (node[i].rs) {
                    q.push(node[i].rs);
                }
                node[i].reset();
                t.add_or_insert(i);
            }
        }
        tr[r].swap(t);
        for (int j = qlast[u]; j; j = qnext[j]) {
            qans[j] = tr[r].query(qty[j], qy[j]);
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
        merge_solve(u);
    };
    dfi = 0;
    dfs_tarjan(1, 0);
    dfi = 0;
    dfs_tree(1);
    for (int i = 1; i <= Q; i ++) {
        printf("%d\n", qans[i]);
    }
    return 0;
}