#include <cstdio>
#pragma GCC optimize("Ofast,no-stack-protector,unroll-loops,fast-math")
#pragma GCC target("sse,sse2,sse3,ssse3,sse4.1,sse4.2,avx,avx2,popcnt,tune=native")
#include <immintrin.h>
#include <emmintrin.h>

using namespace std;

const int BUFFER_SIZE = 1 << 17;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

typedef unsigned long long u64;
typedef __m128i u128;
typedef __m256i u256;

const int MAX_N = 100000 + 5;
const int BITSET_LENGTH = 784;
const int Bs = 833;
const int MAX_B = MAX_N / Bs + 5;

int N, N0, M, A, Ty, K, ans;
int a[MAX_N], a1[MAX_N], wa[MAX_N << 1];
int Len64, Len128, Len256, Bn, lg[MAX_B];
struct Segment {
    int l, r;
} s[MAX_N];

void init_value() {
    int *ac = wa, *av = wa + MAX_N;
    for (int i = 1; i <= N; i ++) {
        ac[a[i]] ++;
        A = A < a[i] ? a[i] : A;
    }
    for (int i = 1; i <= N; i ++) {
        a1[i] = a1[i - 1] + (ac[a[i]] == 1);
    }
    int A_ = 0;
    for (int i = 1; i <= A; i ++) {
        if (ac[i] > 1) {
            av[i] = A_ ++;
        }
    }
    A = A_;
    N0 = N, N = 0;
    for (int i = 1; i <= N0; i ++) {
        if (ac[a[i]] > 1) {
            a[N ++] = av[a[i]];
        }
    }
}

struct Bitset {
    u256 f[BITSET_LENGTH >> 2];
    Bitset() {
        for (register int i = 0; i != Len256; i += 4) {
            f[i + 0] = _mm256_setzero_si256();
            f[i + 1] = _mm256_setzero_si256();
            f[i + 2] = _mm256_setzero_si256();
            f[i + 3] = _mm256_setzero_si256();
        }
    }
    Bitset(Bitset &t) {
        for (register int i = 0; i != Len256; i += 4) {
            f[i + 0] = t.f[i + 0];
            f[i + 1] = t.f[i + 1];
            f[i + 2] = t.f[i + 2];
            f[i + 3] = t.f[i + 3];
        }
    }
    inline void set(int i) {
        ((u64*)f)[i >> 6] |= 1ull << (i & 63);
    }
    inline int count() const {
        int res = 0;
        for (register int i = 0; i != Len64; i += 4) {
            res += 
            __builtin_popcountll(((u64*)f)[i + 0]) +
            __builtin_popcountll(((u64*)f)[i + 1]) +
            __builtin_popcountll(((u64*)f)[i + 2]) +
            __builtin_popcountll(((u64*)f)[i + 3]);
        }
        return res;
    }
    inline Bitset& operator |= (Bitset &t) {
        for (register int i = 0; i != Len256; i += 4) {
            f[i + 0] |= t.f[i + 0];
            f[i + 1] |= t.f[i + 1];
            f[i + 2] |= t.f[i + 2];
            f[i + 3] |= t.f[i + 3];
        }
        return *this;
    }
};
Bitset *g[15];
char g_space[7 << 20], *g_head = g_space;

void init_bitset() {
    Len64 = A + 63 >> 6;
    for (; Len64 & 15; Len64 ++);
    Len128 = Len64 >> 1;
    Len256 = Len64 >> 2;
    for (; (u64)g_head & 31; g_head ++);
    Bn = (N - 1 + Bs) / Bs;
    for (int i = 2; i <= Bn; i ++) {
        lg[i] = lg[i >> 1] + 1;
    }
    g[0] = (Bitset *)g_head;
    g_head += Bn * sizeof(Bitset);
    for (int i = 0; i < Bn; i ++) {
        Bitset &gi = g[0][i];
        int l = i * Bs, r = (i + 1) * Bs;
        r = r > N ? N : r;
        for (int j = l; j < r; j ++) {
            gi.set(a[j]);
        }
    }
    for (int j = 1; j <= lg[Bn]; j ++) {
        int bn = Bn - (1 << j) + 1, d = 1 << j - 1;
        g[j] = (Bitset *)g_head;
        g_head += bn * sizeof(Bitset);
        Bitset *g0 = g[j], *g1 = g[j - 1];
        for (int i = 0; i < bn; i ++) {
            g0[i] = g1[i], g0[i] |= g1[i + d];
        }
    }
}
void get_bitset(Bitset &s, int l, int r) {
    int bl = (l - 1 + Bs) / Bs, br = r / Bs;
    if (bl >= br) {
        for (int j = l; j < r; j ++) {
            s.set(a[j]);
        }
    } else {
        int i = lg[br - bl];
        Bitset *gg = g[i];
        s |= gg[bl];
        s |= gg[br - (1 << i)];
        int ll = bl * Bs, rr = br * Bs;
        for (int j = l; j < ll; j ++) {
            s.set(a[j]);
        }
        for (int j = rr; j < r; j ++) {
            s.set(a[j]);
        }
    }
}

void my_quick_sort(int x[], int l, int r) {
    register int i = l, j = r, m = x[l + r >> 1], t;
    while (i <= j) {
        for (; x[i] < m; i ++);
        for (; m < x[j]; j --);
        if (i <= j) {
            t = x[i], x[i] = x[j], x[j] = t;
            i ++, j --;
        }
    }
    if (l < j) my_quick_sort(x, l, j);
    if (i < r) my_quick_sort(x, i, r);
}
int my_unique(int x[], int n) {
    int m = 0;
    for (int i = 1; i <= n; i ++) {
        if (!m || x[i] != x[m]) {
            x[++ m] = x[i];
        }
    }
    return m;
}
inline int my_binary_search(int x[], int n, int y) {
    register int l = 1, r = n;
    while (l < r) {
        register int m = l + r >> 1;
        if (x[m] < y) {
            l = m + 1;
        } else {
            r = m;
        }
    }
    return l;
}

int main() {
    N = read_int(), M = read_int(), Ty = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    init_value();
    init_bitset();
    for (int k = 1; k <= M; k ++) {
        K = read_int();
        for (int i = 1; i <= K; i ++) {
            int l = read_int(), r = read_int(), t;
            if (Ty && k > 1) {
                l = (l ^ ans) % N0 + 1;
                r = (r ^ ans) % N0 + 1;
            }
            if (l > r) t = l, l = r, r = t;
            s[i].l = l, s[i].r = r;
        }
        int n = 0;
        for (int i = 1; i <= K; i ++) {
            wa[++ n] = s[i].l;
            wa[++ n] = s[i].r + 1;
        }
        my_quick_sort(wa, 1, n);
        n = my_unique(wa, n);
        int *wt = wa + MAX_N;
        for (int i = 0; i <= n; i ++) {
            wt[i] = 0;
        }
        for (int i = 1; i <= K; i ++) {
            int l = my_binary_search(wa, n, s[i].l);
            int r = my_binary_search(wa, n, s[i].r + 1);
            wt[l] ++, wt[r] --;
        }
        K = 0;
        for (int i = 1, l = 1; i <= n; i ++) {
            wt[i] += wt[i - 1];
            if (wt[i - 1] && !wt[i]) {
                s[K ++] = (Segment) {l, wa[i] - 1};
            } else if (!wt[i - 1] && wt[i]) {
                l = wa[i];
            }
        }
        ans = 0;
        Bitset b;
        for (int i = 0; i < K; i ++) {
            int l = s[i].l, r = s[i].r;
            ans += a1[r] - a1[l - 1];
            l = l - a1[l - 1] - 1;
            r = r - a1[r];
            if (l < r) get_bitset(b, l, r);
        }
        ans += b.count();
        printf("%d\n", ans);
    }
    return 0;
}