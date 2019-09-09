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

    const int MAX_N = 500000 + 5;
    const int MAX_E = 1000000 + 5;
    const int P = 998244353;
    struct Edge {
        int y, next;
        Edge() : y(0), next(0) {}
    };
    int N;
    static Edge e[MAX_E];
    static int elast[MAX_N], fath[MAX_N], depth[MAX_N];
    int n;
    static int a[MAX_N];
    N = read_int();
    for (int i = 1, j = 0; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        e[++ j].y = y;
        e[j].next = elast[x];
        elast[x] = j;
        e[++ j].y = x;
        e[j].next = elast[y];
        elast[y] = j;
    }
    function<void(int, int)> dfs1 = [&] (int u, int fa) {
        fath[u] = fa;
        depth[u] = depth[fa] + 1;
        for (int j = elast[u]; j; j = e[j].next) {
            if (e[j].y != fa) {
                dfs1(e[j].y, u);
            }
        }
    };
    auto find_far = [&] (int u) {
        dfs1(u, 0);
        int md = 0, mu = 0;
        for (int i = 1; i <= N; i ++) {
            if (md < depth[i]) {
                md = depth[i];
                mu = i;
            }
        }
        return mu;
    };
    int A = find_far(1);
    int B = find_far(A);
    int D = depth[B] - 1;
    int C = [&] () {
        int u = B;
        for (int i = D >> 1; i >= 1; i --) {
            u = fath[u];
        }
        return u;
    } ();
    // printf("clock() = %d\n", clock());
    function<void(int, int)> dfs2 = [&] (int u, int fa) {
        depth[u] = depth[fa] + 1;
        int son_cnt = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            if (e[j].y != fa) {
                son_cnt ++;
                dfs2(e[j].y, u);
            }
        }
        if (son_cnt == 0) {
            if (depth[u] == D >> 1) {
                a[n] ++;
            } else {
                a[0] ++;
            }
        }
    };
    n = 0;
    if (D & 1) {
        n ++;
        depth[fath[C]] = -1;
        dfs2(C, fath[C]);
        n ++;
        depth[C] = -1;
        dfs2(fath[C], C);
    } else {
        depth[C] = 0;
        for (int j = elast[C]; j; j = e[j].next) {
            n ++;
            dfs2(e[j].y, C);
            n -= a[n] == 0;
        }
    }
    // printf("clock() = %d\n", clock());
    int M = 0;
    static int inv[MAX_N], fac[MAX_N], inv_fac[MAX_N], ef[MAX_N];
    for (int i = 0; i <= n; i ++) {
        M += a[i];
    }
    inv[1] = 1;
    for (int i = 2; i <= M; i ++) {
        inv[i] = 1ll * (P - P / i) * inv[P % i] % P;
    }
    fac[0] = 1;
    for (int i = 1; i <= M; i ++) {
        fac[i] = 1ll * fac[i - 1] * i % P;
    }
    inv_fac[0] = 1;
    for (int i = 1; i <= M; i ++) {
        inv_fac[i] = 1ll * inv_fac[i - 1] * inv[i] % P;
    }
    for (int i = M - a[0]; i >= 1; i --) {
        ef[i] = (ef[i + 1] + 1ll * M * inv[i]) % P;
    }
    int ans = 0;
    for (int i = 1; i <= n; i ++) {
        for (int j = 0; j < a[i]; j ++) {
            int t = fac[a[i]];
            t = 1ll * t * inv_fac[j] % P;
            t = 1ll * t * fac[M - a[0] - a[i] + j - 1] % P;
            t = 1ll * t * (M - a[0] - a[i]) % P;
            t = 1ll * t * inv_fac[M - a[0]] % P;
            t = 1ll * t * ef[a[i] - j + 1] % P;
            ans += t;
            ans -= ans >= P ? P : 0;
        }
    }
    printf("%d\n", ans);
    // printf("clock() = %d\n", clock());
    return 0;
}