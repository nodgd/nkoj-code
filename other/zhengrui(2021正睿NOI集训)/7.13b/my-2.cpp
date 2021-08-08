#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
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

typedef long long i64;
const int MAX_N = 200000 + 5;
const int Bs = 1111;
const int MAX_BN = MAX_N / Bs + 5;
const i64 INF64 = 1e18;

int N, Q, Bn;
int a[MAX_N], al[MAX_N], ar[MAX_N];
int h[MAX_N], ph[MAX_N], nh;
i64 ah[MAX_N];
struct BlockData {
    int l, r;
    i64* g;         // [l, r]
    i64* f[Bs + 5]; // [r + 1, N)
} b[MAX_BN][2];

i64* new_array_i64(int n) {
    i64 *p = new i64[n];
    memset(p, 0, sizeof(i64) * n);
    return p;
}
void heap_shift_up(int i) {
    int j = i >> 1, t = h[i];
    while (j >= 1) {
        if (ah[t] > ah[h[j]]) {
            ph[h[i] = h[j]] = i;
            i = j, j = i >> 1;
        } else break;
    }
    ph[h[i] = t] = i;
}
void heap_shift_down(int i) {
    int j = i << 1, t = h[i];
    while (j <= nh) {
        j += j < nh && ah[h[j]] < ah[h[j + 1]];
        if (ah[t] < ah[h[j]]) {
            ph[h[i] = h[j]] = i;
            i = j, j = i << 1;
        } else break;
    }
    ph[h[i] = t] = i;
}
void init_suffix(BlockData &bk, int l, int r) {
    if (r >= N) return;
    
    printf("l=%d, r=%d\n", l, r);
    printf("a=");
    for (int i = l; i <= r; i ++) {
        printf("%d,", a[i]);
    }
    printf(" $$$$ ");
    for (int i = r + 1; i < N; i ++) {
        printf("%d,", a[i]);
    }
    printf("\n");
    fflush(stdout);
    

    bk.l = l, bk.r = r;
    bk.f[r + 2 - l] = new_array_i64(1);
    bk.f[r + 1 - l] = new_array_i64(2);
    for (int i = r; i >= l; i --) {
        i64 *f0 = bk.f[i - l] = new_array_i64(r - i + 5 >> 1);
        i64 *f1 = bk.f[i + 1 - l];
        i64 *f2 = bk.f[i + 2 - l];
        for (int j = 1; j << 1 <= r - i + 2; j ++) {
            f0[j] = max(f1[j], f2[j - 1] + a[i]);
        }
    }

    printf("    f=\n");
    for (int i = r; i >= l; i --) {
        printf("    [%d,%d]", i, a[i]);
        // printf("%d,", a[i]);
        for (int j = 2, _ = 0; j << 1 <= r - i + 2; j ++) {
            i64 t = bk.f[i - l + 2][j - 1] - bk.f[i - l + 2][j - 2];
            if (t < a[i] && !_) printf("%lld,", a[i]), _ = 1;
            printf("%lld,", t);
            // printf("%lld,", bk.f[i - l][j] - bk.f[i - l][j - 1]);
        }
        printf("\n");
        printf("    [%d,%d]", i, a[i]);
        for (int j = 1; j << 1 <= r - i + 2; j ++) {
            printf("%lld,", bk.f[i - l + 1][j] - bk.f[i - l + 1][j - 1]);
            // printf("%lld,", bk.f[i - l][j] - bk.f[i - l][j - 1]);
        }
        printf("\n");
        printf("    [%d,%d]", i, a[i]);
        for (int j = 1; j << 1 <= r - i + 2; j ++) {
            printf("%lld,", bk.f[i - l][j] - bk.f[i - l][j - 1]);
            // printf("%lld,", bk.f[i - l][j] - bk.f[i - l][j - 1]);
        }
        printf("\n");
        printf("\n");
    }
    fflush(stdout);
    exit(0);

    nh = 0;
    for (int i = r + 1; i < N; i ++) {
        ah[i] = a[i], al[i] = i - 1, ar[i] = i + 1;
        h[++ nh] = i, ph[i] = nh;
    }
    ah[r] = ah[N] = 0;
    for (int i = nh >> 1; i >= 1; i --) {
        heap_shift_down(i);
    }
    bk.g = new_array_i64(N - r + 2 >> 1);
    for (int i = 1; i << 1 <= N - r; i ++) {
        // printf("h="), fflush(stdout);
        // for (int e = 1; e <= nh; e ++) printf("(%d,%lld),", h[e], ah[h[e]]);
        // printf("\n");
        // fflush(stdout);

        int j = h[1], jl = al[j], jr = ar[j], p;
        bk.g[i] = bk.g[i - 1] + ah[j];
        ah[j] = ah[jl] + ah[jr] - ah[j];
        if (r < jl) {
            ah[jl] = -INF64;
            p = ph[jl], ph[jl] = 0;
            ph[h[p] = h[nh --]] = p;
            heap_shift_down(p);
            heap_shift_up(p);
            ar[al[j] = al[jl]] = j;
        }
        if (jr < N) {
            ah[jr] = -INF64;
            
            p = ph[jr], ph[jr] = 0;
            ph[h[p] = h[nh --]] = p;
            heap_shift_down(p);
            heap_shift_up(p);
            al[ar[j] = ar[jr]] = j;
        }
        if (r < jl && jr < N) {
            // ah[j] = t;
            heap_shift_down(1);
        } else {
            ph[h[1] = h[nh --]] = 1, ph[j] = 0;
            heap_shift_down(1);
            ar[al[j]] = ar[j], al[ar[j]] = al[j];
        }
    }

    // printf("g=");
    // for (int i = 0; i << 1 <= N - r; i ++) {
    //     printf("%lld,", bk.g[i]);
    // }
    // printf("\n\n");
    // fflush(stdout);
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 0; i < N; i ++) {
        a[i] = read_int();
    }
    Bn = (N - 1) / Bs + 1;
    for (int k = 0; k < Bn; k ++) {
        int l = k * Bs, r = min(N, (k + 1) * Bs) - 1;
        init_suffix(b[k][0], l, r);
        init_suffix(b[k][1], l, r + 1);
    }
    fprintf(stderr, "clock=%d\n", clock());


    while (1);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}