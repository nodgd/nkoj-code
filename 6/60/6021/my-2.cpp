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
    int N, M;
    int A, B, C, D;
    static Edge e[MAX_E];
    static int elast[MAX_N], du[MAX_N], fath[MAX_N], depth[MAX_N];
    static int q[MAX_N];
    int n;
    static int a[MAX_N];
    N = read_int();
    for (int i = 1, j = 0; i < N; i ++) {
        int x = read_int();
        int y = read_int();
        du[x] ++;
        du[y] ++;
        e[++ j].y = y;
        e[j].next = elast[x];
        elast[x] = j;
        e[++ j].y = x;
        e[j].next = elast[y];
        elast[y] = j;
    }
    M = 0;
    for (int i = 1; i <= N; i ++) {
        M += du[i] == 1;
    }
    auto bfs = [&] (int u, int ty) {
        int q_head = 0, q_tail = 1;
        q[0] = u;
        depth[u] = depth[fath[u]] + 1;
        while (q_head != q_tail) {
            u = q[q_head ++];
            for (int j = elast[u]; j; j = e[j].next) {
                int v = e[j].y;
                if (v != fath[u]) {
                    fath[v] = u;
                    depth[v] = depth[u] + 1;
                    q[q_tail ++] = v;
                }
            }
        }
        if (ty == 1) {
            return q[q_tail - 1];
        } else {
            int res = 0;
            for (int i = q_tail - 1; i >= 0; i --) {
                u = q[i];
                res += du[u] == 1 && depth[u] == D >> 1;
            }
            return res;
        }
    };
    // printf("clock0() = %d\n", clock());
    fath[1] = 0;
    A = bfs(1, 1);
    // printf("clock1() = %d\n", clock());
    fath[A] = 0;
    B = bfs(A, 1);
    // printf("clock2() = %d\n", clock());
    D = depth[B] - 1;
    C = B;
    for (int i = D >> 1; i >= 1; i --) {
        C = fath[C];
    }
    n = 0;
    if (D & 1) {
        int c = fath[C];
        depth[c] = -1;
        fath[C] = c;
        a[++ n] = bfs(C, 2);
        depth[C] = -1;
        fath[c] = C;
        a[++ n] = bfs(c, 2);
    } else {
        depth[C] = 0;
        for (int j = elast[C]; j; j = e[j].next) {
            int v = e[j].y;
            fath[v] = C;
            a[++ n] = bfs(v, 2);
            n -= a[n] == 0;
        }
    }
    // printf("clock() = %d\n", clock());
    static int inv[MAX_N], fac[MAX_N], inv_fac[MAX_N], ef[MAX_N];
    a[0] = M;
    for (int i = 1; i <= n; i ++) {
        a[0] -= a[i];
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
    return 0;
}