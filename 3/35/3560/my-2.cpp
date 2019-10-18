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
    static int size[MAX_N], fath[MAX_N], depth[MAX_N], dis[MAX_N], son[MAX_N], anc[MAX_N];
    static int pa[MAX_N], pb[MAX_N], pd[MAX_N], pj[MAX_N], pl[MAX_N], pr[MAX_N];
    static int nid[MAX_N], top[MAX_N], uid[MAX_N];
    static int K, ev[MAX_N];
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
    function<void(int, int)> dfs_tcp_1 = [&] (int u, int fa) {
        fath[u] = fa;
        size[u] = 1;
        depth[u] = depth[fa] + 1;
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa) {
                dis[v] = dis[u] + ez[j];
                dfs_tcp_1(v, u);
                size[u] += size[v];
                son[u] = size[son[u]] < size[v] ? v : son[u];
            }
        }
    };
    function<void(int, int)> dfs_tcp_2 = [&] (int u, int anc_) {
        anc[u] = anc_;
        if (son[u]) {
            dfs_tcp_2(son[u], anc_);
        }
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fath[u] && v != son[u]) {
                dfs_tcp_2(v, v);
            }
        }
    };
    dfs_tcp_1(1, 0);
    dfs_tcp_2(1, 1);
    function<int(int, int)> get_lca = [&] (int u, int v) {
        while (anc[u] != anc[v]) {
            if (depth[anc[u]] > depth[anc[v]]) {
                u = fath[anc[u]];
            } else {
                v = fath[anc[v]];
            }
        }
        return depth[u] < depth[v] ? u : v;
    };
    function<int(int, int)> get_dis = [&] (int u, int v) {
        int t = get_lca(u, v);
        return dis[u] + dis[v] - dis[t] * 2;
    };
    for (int i = 1; i <= M; i ++) {
        pa[i] = read_int();
        pb[i] = read_int();
        pd[i] = get_dis(pa[i], pb[i]);
        pj[i] = i;
    }
    sort(pj + 1, pj + 1 + M, [&] (int i, int j) {
        return pd[i] > pd[j];
    });
    function<void()> create_new_id = [&] () {
        for (int i = 1; i <= N; i ++) {
            nid[i] = -1;
        }
        int u = pa[pj[1]];
        int v = pb[pj[1]];
        int t = get_lca(u, v);
        K = depth[u] + depth[v] - depth[t] * 2;
        for (int x = u, i = 0; x != t; x = fath[x], i ++) {
            nid[x] = i;
            uid[i] = x;
            ev[i + 1] = dis[x] - dis[fath[x]];
        }
        nid[t] = depth[u] - depth[t];
        uid[nid[t]] = t;
        for (int x = v, i = K; x != t; x = fath[x], i --) {
            nid[x] = i;
            uid[i] = x;
            ev[i] = dis[x] - dis[fath[x]];
        }
    };
    create_new_id();
    // printf("K = %d\n", K);
    function<void(int, int)> dfs_top = [&] (int u, int fa) {
        top[u] = top[fa];
        for (int j = elast[u]; j; j = enext[j]) {
            int v = ey[j];
            if (v != fa && nid[v] < 0) {
                dfs_top(v, u);
            }
        }
    };
    for (int i = 0; i <= K; i ++) {
        int u = uid[i];
        top[u] = u;
        dfs_top(u, u);
    }
    // for (int i = 1; i <= N; i ++) {
    //     printf("i=%d,nid=%d,top=%d\n", i, nid[i], top[i]);
    // }
    int L = 0, R = K;
    for (int i = 1; i <= M; i ++) {
        int j = pj[i];
        int l = nid[top[pa[j]]];
        int r = nid[top[pb[j]]];
        if (l > r) {
            swap(l, r);
        }
        L = L < l ? l : L;
        R = R > r ? r : R;
        if (L >= R) {
            M = i - 1;
            break;
        }
        pl[i] = L;
        pr[i] = R;
        // printf("i=%d,L=%d,R=%d\n", i, L, R);
    }
    // printf("flag3\n");
    int ans = pd[pj[1]], d1 = pd[pj[1]];
    for (int i = M, me = -1; i >= 1; i --) {
        int l = pl[i];
        int r = pr[i];
        for (int j = l + 1; j <= r && ev[j] >= 0; j ++) {
            me = me < ev[j] ? ev[j] : me;
            ev[j] = -1;
        }
        for (int j = r; j >= l + 1 && ev[j] >= 0; j --) {
            me = me < ev[j] ? ev[j] : me;
            ev[j] = -1;
        }
        int tmp = max(d1 - me, pd[pj[i + 1]]);
        ans = ans > tmp ? tmp : ans;
    }
    printf("%d\n", ans);
    return 0;
}