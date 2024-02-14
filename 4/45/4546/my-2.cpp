#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), ans_flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        ans_flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return ans_flag ? -x : x;
}

char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 30000 + 5;
const int P = 10007;
const int MAX_M = 128;

int N, M, Q;
int val[MAX_N];
int elast[MAX_N], ey[MAX_N << 1], enext[MAX_N << 1];
int fath[MAX_N], siz[MAX_N], son[MAX_N];

void dfs_tcp_1(int u, int fa) {
    fath[u] = fa, siz[u] = 1;
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fa) {
            dfs_tcp_1(v, u);
            siz[u] += siz[v];
            son[u] = siz[son[u]] < siz[v] ? v : son[u];
        }
    }
}

int inv[P + 5];
typedef short Vec[MAX_M];

Vec base[MAX_M];

void mov(Vec &b, const Vec &a) {    // b = a
    for (int i = 0; i < M; i ++) {
        b[i] = a[i];
    }
}
void add_eq(Vec &b, const Vec &a) { // b += a
    for (int i = 0; i < M; i ++) {
        b[i] += a[i], b[i] -= b[i] >= P ? P : 0;
    }
}
void add(Vec &c, const Vec &a, const Vec &b) {  // c = a + b
    for (int i = 0; i < M; i += 4) {
        c[i    ] = a[i    ] + b[i    ], c[i    ] -= c[i    ] >= P ? P : 0;
        c[i + 1] = a[i + 1] + b[i + 1], c[i + 1] -= c[i + 1] >= P ? P : 0;
        c[i + 2] = a[i + 2] + b[i + 2], c[i + 2] -= c[i + 2] >= P ? P : 0;
        c[i + 3] = a[i + 3] + b[i + 3], c[i + 3] -= c[i + 3] >= P ? P : 0;
    }
}
void sub_eq(Vec &b, const Vec &a) { // b -= a
    for (int i = 0; i < M; i += 4) {
        b[i    ] -= a[i    ], b[i    ] += b[i    ] < 0 ? P : 0;
        b[i + 1] -= a[i + 1], b[i + 1] += b[i + 1] < 0 ? P : 0;
        b[i + 2] -= a[i + 2], b[i + 2] += b[i + 2] < 0 ? P : 0;
        b[i + 3] -= a[i + 3], b[i + 3] += b[i + 3] < 0 ? P : 0;
    }
}
void mul_eq(Vec &b, const Vec &a) { // b *= a
    for (int i = 0; i < M; i += 4) {
        b[i    ] = (int)b[i    ] * a[i    ] % P;
        b[i + 1] = (int)b[i + 1] * a[i + 1] % P;
        b[i + 2] = (int)b[i + 2] * a[i + 2] % P;
        b[i + 3] = (int)b[i + 3] * a[i + 3] % P;
    }
}
void add_mul_eq(Vec &c, const Vec &a, const Vec &b) {   // c += a * b
    for (int i = 0; i < M; i += 4) {
        c[i    ] = (c[i    ] + (int)b[i    ] * a[i    ]) % P;
        c[i + 1] = (c[i + 1] + (int)b[i + 1] * a[i + 1]) % P;
        c[i + 2] = (c[i + 2] + (int)b[i + 2] * a[i + 2]) % P;
        c[i + 3] = (c[i + 3] + (int)b[i + 3] * a[i + 3]) % P;
    }
}
void mulc_eq(Vec &bp, Vec &bc, const Vec &a) {  // (bp, bc) *= a
    for (int i = 0; i < M; i += 4) {
        a[i    ] ? bp[i    ] = (int)bp[i    ] * a[i    ] % P : ++ bc[i    ];
        a[i + 1] ? bp[i + 1] = (int)bp[i + 1] * a[i + 1] % P : ++ bc[i + 1];
        a[i + 2] ? bp[i + 2] = (int)bp[i + 2] * a[i + 2] % P : ++ bc[i + 2];
        a[i + 3] ? bp[i + 3] = (int)bp[i + 3] * a[i + 3] % P : ++ bc[i + 3];
    }
}
void mulc1_eq(Vec &bp, Vec &bc, const Vec &a) {  // (bp, bc) *= (a + 1)
    for (int i = 0; i < M; i += 4) {
        a[i    ] + 1 != P ? bp[i    ] = (int)bp[i    ] * (a[i    ] + 1) % P : ++ bc[i    ];
        a[i + 1] + 1 != P ? bp[i + 1] = (int)bp[i + 1] * (a[i + 1] + 1) % P : ++ bc[i + 1];
        a[i + 2] + 1 != P ? bp[i + 2] = (int)bp[i + 2] * (a[i + 2] + 1) % P : ++ bc[i + 2];
        a[i + 3] + 1 != P ? bp[i + 3] = (int)bp[i + 3] * (a[i + 3] + 1) % P : ++ bc[i + 3];
    }
}
void divc_eq(Vec &bp, Vec &bc, const Vec &a) {  // (bp, bc) /= a
    for (int i = 0; i < M; i += 4) {
        a[i    ] ? bp[i    ] = (int)bp[i    ] * inv[a[i    ]] % P : -- bc[i    ];
        a[i + 1] ? bp[i + 1] = (int)bp[i + 1] * inv[a[i + 1]] % P : -- bc[i + 1];
        a[i + 2] ? bp[i + 2] = (int)bp[i + 2] * inv[a[i + 2]] % P : -- bc[i + 2];
        a[i + 3] ? bp[i + 3] = (int)bp[i + 3] * inv[a[i + 3]] % P : -- bc[i + 3];
    }
}
void divc1_eq(Vec &bp, Vec &bc, const Vec &a) {  // (bp, bc) /= (a + 1)
    for (int i = 0; i < M; i += 4) {
        a[i    ] + 1 != P ? bp[i    ] = (int)bp[i    ] * inv[a[i    ] + 1] % P : -- bc[i    ];
        a[i + 1] + 1 != P ? bp[i + 1] = (int)bp[i + 1] * inv[a[i + 1] + 1] % P : -- bc[i + 1];
        a[i + 2] + 1 != P ? bp[i + 2] = (int)bp[i + 2] * inv[a[i + 2] + 1] % P : -- bc[i + 2];
        a[i + 3] + 1 != P ? bp[i + 3] = (int)bp[i + 3] * inv[a[i + 3] + 1] % P : -- bc[i + 3];
    }
}
void merge(Vec &b, const Vec &ap, const Vec &ac) {  // b = (ap, ac)
    for (int i = 0; i < M; i += 4) {
        b[i    ] = ac[i    ] ? 0 : ap[i    ];
        b[i + 1] = ac[i + 1] ? 0 : ap[i + 1];
        b[i + 2] = ac[i + 2] ? 0 : ap[i + 2];
        b[i + 3] = ac[i + 3] ? 0 : ap[i + 3];
    }
}
void fwt(Vec &a, int ty) {
    static int aa[MAX_M];
    for (int i = 0; i < M; i ++) aa[i] = a[i];
    for (int m = 1; m < M; m <<= 1) {
        for (int k = 0; k < M; k += m << 1) {
            for (int i = k; i < k + m; i ++) {
                int t0 = aa[i], t1 = aa[i + m];
                aa[i] = t0 + t1, aa[i + m] = t0 - t1;
            }
        }
    }
    for (int i = 0; i < M; i ++) a[i] = (aa[i] + P * 128) % P;
    if (ty == 1) return;
    for (int i = 0; i < M; i ++) a[i] = a[i] * inv[M] % P;
}
void init_fwt_base() {
    inv[1] = 1;
    for (int i = 2; i < P; i ++) {
        inv[i] = (P - P / i) * inv[P % i] % P;
    }
    for (int i = 0; i < M; i ++) {
        base[i][i] = 1;
        fwt(base[i], 1);
    }
}

/*
f0[u] = base[val[u]] * \prod_{v} (f0[v] + base[0])
f1[u] = f0[u] + \sum_{v} f1[v]

g0p[u], g0c[u] = base[val[u]] * \prod_{v != son} (f0[v] + base[0])
g1[u] = \sum_{v != son} f1[v]

f0[u] = g0[u] * f0[son] + g0[u]                     = A * f0[son] + B
f1[u] = g0[u] * f0[son] + f1[son] + (g1[u] + g0[u]) = f1[son] + C * f0[son] + D
*/
Vec g0p[MAX_N], g0c[MAX_N], g0[MAX_N], g1[MAX_N];

struct Matrix {
    Vec A, B, C, D;
    Matrix() {
        memset(this, 0, sizeof(*this));
    }
    void reset(int u) {
        merge(g0[u], g0p[u], g0c[u]);
        mov(A, g0[u]);
        mov(B, g0[u]);
        mov(C, g0[u]);
        mov(D, g0[u]), add_eq(D, g1[u]);
    }
    void operator *= (const Matrix &b) {
        // c.D = D + b.D + C * b.B
        // c.C = C * b.A + b.C
        // c.B = B + A * b.B
        // c.A = A * b.A
        for (int i = 0; i < M; i ++) {
            D[i] = (D[i] + b.D[i] + (int)C[i] * b.B[i]) % P;
            C[i] = ((int)C[i] * b.A[i] + b.C[i]) % P;
            B[i] = (B[i] + (int)A[i] * b.B[i]) % P;
            A[i] = (int)A[i] * b.A[i] % P;
        }
    }
};
struct GBT_Node {
    int ls, rs, fath, ty;
    Matrix self, prod;
} node[MAX_N];
int Rt;

void gbt_update(int u) {
    if (!node[u].ls) {
        node[u].prod = node[u].self;
    } else {
        node[u].prod = node[node[u].ls].prod;
        node[u].prod *= node[u].self;
    }
    if (node[u].rs) {
        node[u].prod *= node[node[u].rs].prod;
    }
}
int gbt_build(int ul, int ur, int fa_) {
    int u = ul;
    for (; siz[son[u]] - siz[ur] << 1 >= siz[ul] - siz[ur]; u = son[u]);
    node[u].fath = fa_;
    mov(g0p[u], base[val[u]]);
    for (int j = elast[u], v; j; j = enext[j]) {
        if ((v = ey[j]) != fath[u] && v != son[u]) {
            v = gbt_build(v, 0, u);
            mulc1_eq(g0p[u], g0c[u], node[v].prod.B);
            add_eq(g1[u], node[v].prod.D);
        }
    }
    node[u].self.reset(u);
    if (ul != u) {
        node[u].ls = gbt_build(ul, u, u);
        node[node[u].ls].ty = 1;
    }
    if (son[u] != ur) {
        node[u].rs = gbt_build(son[u], ur, u);
        node[node[u].rs].ty = 2;
    }
    gbt_update(u);
    return u;
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        val[i] = read_int();
    }
    for (int i = 1, j = 2; i < N; i ++) {
        int x = read_int(), y = read_int();
        ey[j] = y, enext[j] = elast[x], elast[x] = j ++;
        ey[j] = x, enext[j] = elast[y], elast[y] = j ++;
    }
    dfs_tcp_1(1, 0);
    init_fwt_base();
    Rt = gbt_build(1, 0, 0);
    int ans_flag = 1;
    for (Q = read_int(); Q --; ) {
        char op = read_char();
        for (; op < 'A'; op = read_char());
        if (op == 'C') {
            int u = read_int(), val_ = read_int();
            divc_eq(g0p[u], g0c[u], base[val[u]]);
            mulc_eq(g0p[u], g0c[u], base[val_]);
            node[u].self.reset(u);
            val[u] = val_;
            for (; u; u = node[u].fath) {
                int fa = node[u].fath;
                if (!node[u].ty) {
                    add(g1[0], node[u].prod.B, base[0]);
                    divc_eq(g0p[fa], g0c[fa], g1[0]);
                    sub_eq(g1[fa], node[u].prod.D);
                }
                gbt_update(u);
                if (!node[u].ty) {
                    mulc1_eq(g0p[fa], g0c[fa], node[u].prod.B);
                    add_eq(g1[fa], node[u].prod.D);
                    node[fa].self.reset(fa);
                }
            }
            ans_flag = 1;
        } else {
            int v = read_int();
            if (ans_flag) {
                mov(g1[0], node[Rt].prod.D);
                fwt(g1[0], -1);
                ans_flag = 0;
            }
            write_int(g1[0][v]), write_char('\n');
        }
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}