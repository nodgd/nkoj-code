#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;
const int P = 998244353;

inline int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}
struct Tuple {
    int a, b, c, d;
    Tuple() : a(0), b(0), c(0), d(0) {}
    Tuple(int a_, int b_, int c_, int d_) : a(a_), b(b_), c(c_), d(d_) {}
    Tuple operator + (const Tuple &t) const {
        Tuple r(a + t.a, b + t.b, c + t.c, d + t.d);
        r.a -= r.a >= P ? P : 0;
        r.b -= r.b >= P ? P : 0;
        r.c -= r.c >= P ? P : 0;
        r.d -= r.d >= P ? P : 0;
        return r;
    }
    Tuple operator - (const Tuple &t) const {
        Tuple r(a - t.a, b - t.b, c - t.c, d - t.d);
        r.a += r.a < 0 ? P : 0;
        r.b += r.b < 0 ? P : 0;
        r.c += r.c < 0 ? P : 0;
        r.d += r.d < 0 ? P : 0;
        return r;
    }
    Tuple operator * (const Tuple &t) const {
        return Tuple(
            1ll * a * t.a % P,
            (1ll * a * t.b + 1ll * b * t.a) % P,
            (1ll * a * t.c + 1ll * c * t.a) % P,
            (1ll * a * t.d + 1ll * d * t.a + 1ll * b * t.c + 1ll * c * t.b) % P
        );
    }
    Tuple get_inv() const {
        Tuple r;
        r.a = power_mod(a, P - 2);
        r.b = 1ll * (P - r.a) * r.a % P * b % P;
        r.c = 1ll * (P - r.a) * r.a % P * c % P;
        r.d = (1ll * r.a * d + 1ll * b * r.c + 1ll * c * r.b) % P * (P - r.a) % P;
        return r;
    }
};

int N, M;
Tuple A[MAX_N][MAX_N], Ans;

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        Tuple t(1, c, d, 1ll * c * d % P);
        A[a][a] = A[a][a] + t;
        A[b][b] = A[b][b] + t;
        A[a][b] = A[a][b] - t;
        A[b][a] = A[b][a] - t;
    }
    Ans = Tuple(1, 0, 0, 0);
    int f = 1;
    for (int i = 1, k; i < N; i ++) {
        for (k = i; A[k][i].a == 0; k ++);
        if (k != i) {
            f = P - f;
            for (int j = i; j < N; j ++) {
                swap(A[i][j], A[k][j]);
            }
        }
        Ans = Ans * A[i][i];
        Tuple t = A[i][i].get_inv();
        for (int j = i; j < N; j ++) {
            A[i][j] = A[i][j] * t;
        }
        for (k = i + 1; k < N; k ++) {
            for (int j = N - 1; j >= i; j --) {
                A[k][j] = A[k][j] - A[i][j] * A[k][i];
            }
        }
    }
    f = 1ll * f * Ans.d;
    printf("%d\n", f);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}