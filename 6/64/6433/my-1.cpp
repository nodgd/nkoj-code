#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 234567 + 5;
const int MAX_NTT = 1 << 19 | 5;
const int P = 998244353, g = 3;

int N, A, B;
int ans, ans_pub, ans_item[MAX_N];
int elast[MAX_N];
struct Edge {
    int y, next;
} e[MAX_N << 1];
int fath[MAX_N], siz[MAX_N];
int M, c[MAX_N];

void dfs_init(int u, int fa) {
    fath[u] = fa;
    siz[u] = 1;
    for (int j = elast[u]; j; j = e[j].next) {
        int v = e[j].y;
        if (v != fa) {
            dfs_init(v, u);
            siz[u] += siz[v];
        }
    }
}

inline int power_mod(int a, int b) {
    int c = 1;
    while (b) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
        b >>= 1;
    }
    return c;
}
namespace Poly {
    void ntt(int a[], int n, int ty) {
        for (int i = 0, j = 0; i < n; i ++) {
            if (i < j) swap(a[i], a[j]);
            for (int k = n >> 1; (j ^= k) < k; k >>= 1);
        }
        static int w[MAX_NTT];
        w[0] = 1;
        for (int m = 1; m < n; m <<= 1) {
            int ww = power_mod(g, P - 1 + ty * (P - 1) / (m << 1));
            for (int i = m - 2; i >= 0; i -= 2) {
                w[i + 1] = 1ll * (w[i] = w[i >> 1]) * ww % P;
            }
            for (int k = 0; k < n; k += m << 1) {
                for (int i = k; i < k + m; i ++) {
                    int t0 = a[i];
                    int t1 = 1ll * a[i + m] * w[i - k] % P;
                    a[i] = t0 + t1 - (t0 + t1 >= P ? P : 0);
                    a[i + m] = t0 - t1 + (t0 - t1 < 0 ? P : 0);
                }
            }
        }
        if (ty == 1) return;
        int t = power_mod(n, P - 2);
        for (int i = 0; i < n; i ++) {
            a[i] = 1ll * a[i] * t % P;
        }
    }
    void mul(const int a[], int na, const int b[], int nb, int c[]) {
        static int aa[MAX_NTT], bb[MAX_NTT], n;
        for (n = 1; n < na + nb - 1; n <<= 1);
        for (int i = 0; i < na; i ++) aa[i] = a[i];
        for (int i = 0; i < nb; i ++) bb[i] = b[i];
        ntt(aa, n, 1);
        ntt(bb, n, 1);
        for (int i = 0; i < n; i ++) aa[i] = 1ll * aa[i] * bb[i] % P;
        ntt(aa, n, -1);
        for (int i = 0; i < na + nb - 1; i ++) c[i] = aa[i];
        for (int i = 0; i < n; i ++) aa[i] = 0;
        for (int i = 0; i < n; i ++) bb[i] = 0;
    }
    void inv(const int a[], int na, int b[], int nb) {
        static int c[MAX_NTT];
        for (int i = 0; i < nb; i ++) b[i] = 0;
        b[0] = power_mod(a[0], P - 2);
        for (int m = 1; m < nb; m <<= 1) {
            for (int i = 0; i < na && i < m << 1; i ++) c[i] = a[i];
            for (int i = na; i < m << 1; i ++) c[i] = 0;
            ntt(c, m << 2, 1);
            ntt(b, m << 2, 1);
            for (int i = 0; i < m << 2; i ++) 
                b[i] = (2 - 1ll * c[i] * b[i] % P + P) * b[i] % P;
            ntt(b, m << 2, -1);
            for (int i = m << 1; i < m << 2; i ++) b[i] = 0;
        }
        for (int i = 0; i < nb << 1; i ++) c[i] = 0;
    }
    void mod(const int a[], int na, const int b[], int nb, int d[]) {
        static int aa[MAX_NTT], bb[MAX_NTT], c[MAX_NTT];
        int nc = na - nb + 1, n;
        for (n = 1; n < nc; n <<= 1);
        for (int i = 0; i < nb && i < n; i ++) aa[i] = b[nb - 1 - i];
        inv(aa, nb, bb, n);
        for (int i = 0; i < n; i ++) aa[i] = a[na - 1 - i];
        for (int i = n; i < n << 1; i ++) aa[i] = 0;
        for (int i = n; i < n << 1; i ++) bb[i] = 0;
        ntt(aa, n << 1, 1);
        ntt(bb, n << 1, 1);
        for (int i = 0; i < n << 1; i ++) aa[i] = 1ll * aa[i] * bb[i] % P;
        ntt(aa, n << 1, -1);
        for (int i = nc; i < n << 1; i ++) aa[i] = 0;
        for (int i = 0; i < nc; i ++) c[i] = aa[nc - 1 - i];
        for (n = 1; n < na; n <<= 1);
        for (int i = 0; i < na; i ++) aa[i] = a[i];
        for (int i = na; i < n; i ++) aa[i] = 0;
        for (int i = 0; i < nb; i ++) bb[i] = b[i];
        for (int i = nb; i < n; i ++) bb[i] =0;
        ntt(aa, n, 1);
        ntt(bb, n, 1);
        ntt(c, n, 1);
        for (int i = 0; i < n; i ++) {
            aa[i] = aa[i] - 1ll * bb[i] * c[i] % P;
            aa[i] += aa[i] < 0 ? P : 0;
        }
        ntt(aa, n, -1);
        for (int i = 0; i < nb - 1; i ++) d[i] = aa[i];
        for (int i = 0; i < n; i ++) aa[i] = 0;
        for (int i = 0; i < n; i ++) bb[i] = 0;
        for (int i = 0; i < n; i ++) c[i] = 0;
    }
    void der(const int a[], int na, int b[]) {
        for (int i = 0; i + 1 < na; i ++) {
            b[i] = (i + 1ll) * a[i + 1] % P;
        }
        b[na - 1] = 0;
    }
    int* mpe_b[MAX_NTT];
    void mpe_init(const int x[], int i, int l, int r) {
        int *b = new int[r - l + 2];
        if (l == r) {
            b[0] = x[l], b[1] = P - 1;
        } else {
            int mid = l + r >> 1;
            mpe_init(x, i << 1, l, mid);
            mpe_init(x, i << 1 | 1, mid + 1, r);
            mul(mpe_b[i << 1], mid - l + 2, mpe_b[i << 1 | 1], r - mid + 1, b);
        }
        mpe_b[i] = b;
    }
    void mpe_solve(const int a[], int na, const int x[], int y[], int i, int l, int r) {
        const int* aa;
        int n;
        if (na >= r - l + 2) {
            int* aaa = new int[r - l + 1];
            mod(a, na, mpe_b[i], r - l + 2, aaa);
            aa = aaa, n = r - l + 1;
        } else {
            aa = a, n = na;
        }
        if (l == r) {
            int xx = x[l], yy = 0;
            for (int j = n - 1; j >= 0; j --) {
                yy = (1ll * yy * xx + aa[j]) % P;
            }
            y[l] = yy;
        } else {
            int mid = l + r >> 1;
            mpe_solve(aa, n, x, y, i << 1, l, mid);
            mpe_solve(aa, n, x, y, i << 1 | 1, mid + 1, r);
        }
        if (aa != a) {
            delete[] aa;
        }
    }
    void mpe_clear(int i, int l, int r) {
        delete[] mpe_b[i];
        mpe_b[i] = NULL;
        if (l < r) {
            int mid = l + r >> 1;
            mpe_clear(i << 1, l, mid);
            mpe_clear(i << 1 | 1, mid + 1, r);
        }
    }
}

int main() {
    scanf("%d%d%d", &N, &A, &B);
    for (int i = 1, j = 1; i < N; i ++) {
        int x, y;
        scanf("%d%d", &x, &y);
        e[j].y = y;
        e[j].next = elast[x];
        elast[x] = j ++;
        e[j].y = x;
        e[j].next = elast[y];
        elast[y] = j ++;
    }
    dfs_init(B, 0);
    for (int u = A; u; u = fath[u]) {
        c[++ M] = siz[u];
        siz[u] = 0;
    }
    ans_pub = 2;
    for (int i = 1; i <= N; i ++) {
        if (siz[i]) {
            ans_pub = 1ll * ans_pub * siz[i] % P;
        }
    }
    ans_pub = power_mod(ans_pub, P - 2);
    for (int i = 1; i <= N; i ++) {
        ans_pub = 1ll * ans_pub * i % P;
    }
    static int F[MAX_NTT];
    Poly::mpe_init(c, 1, 0, M);
    Poly::der(Poly::mpe_b[1], M + 2, F);
    Poly::mpe_solve(F, M + 1, c, ans_item, 1, 0, M);
    Poly::mpe_clear(1, 0, M);
    for (int k = 0; k <= M; k ++) {
        ans_item[k] = k & 1 ? ans_item[k] : P - ans_item[k];
        ans += power_mod(ans_item[k], P - 2);
        ans -= ans >= P ? P : 0;
    }
    ans = 1ll * ans * ans_pub % P;
    printf("%d\n", ans);
    return 0;
}