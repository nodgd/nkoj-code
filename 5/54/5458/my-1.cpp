#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_M = 5000 + 5;
const int P = 1000000007;

int N, M, Z, ans;
struct Edge {
    int x, y, z;
} e[MAX_M];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}

struct Tuple {
    int c0, c1, c2;
    Tuple(int x = 0) : c0(x), c1(0), c2(0) {}
    Tuple(int x0, int x1, int x2) : c0(x0), c1(x1), c2(x2) {}
    inline bool is_same() const {
        return c0 == c1 && c0 == c2;
    }
    inline bool is_zero() const {
        return !(c0 || c1 || c2);
    }
    inline string str() const {
        string s = "(";
        s += to_string(c0 << 1 < P ? c0 : c0 - P) + ",";
        s += to_string(c1 << 1 < P ? c1 : c0 - P) + ",";
        s += to_string(c2 << 1 < P ? c2 : c0 - P) + ")";
        return s;
    }
    inline Tuple operator + (const Tuple &b) const {
        register Tuple c(c0 + b.c0, c1 + b.c1, c2 + b.c2);
        c.c0 -= c.c0 >= P ? P : 0;
        c.c1 -= c.c1 >= P ? P : 0;
        c.c2 -= c.c2 >= P ? P : 0;
        return c;
    }
    inline Tuple operator - (const Tuple &b) const {
        register Tuple c(c0 - b.c0, c1 - b.c1, c2 - b.c2);
        c.c0 += c.c0 < 0 ? P : 0;
        c.c1 += c.c1 < 0 ? P : 0;
        c.c2 += c.c2 < 0 ? P : 0;
        return c;
    }
    inline Tuple operator * (const Tuple &b) const {
        return Tuple(
            (1ll * c0 * b.c0 + 1ll * c1 * b.c2 + 1ll * c2 * b.c1) % P,
            (1ll * c0 * b.c1 + 1ll * c1 * b.c0 + 1ll * c2 * b.c2) % P,
            (1ll * c0 * b.c2 + 1ll * c1 * b.c1 + 1ll * c2 * b.c0) % P
        );
    }
    inline Tuple inv() const {
        if (is_same()) {
            register int t = power_mod(3ll * c0 % P, P - 2);
            return Tuple(t, t, t);
        } else {
            register int t = (
                1ll * c0 * c0 % P * c0 +
                1ll * c1 * c1 % P * c1 +
                1ll * c2 * c2 % P * c2 -
                3ll * c0 * c1 % P * c2
            ) % P;
            t = power_mod(t >= 0 ? t : t + P, P - 2);
            return Tuple(
                (1ll * c0 * c0 - 1ll * c1 * c2 + 1ll * P * P) % P * t % P,
                (1ll * c2 * c2 - 1ll * c0 * c1 + 1ll * P * P) % P * t % P,
                (1ll * c1 * c1 - 1ll * c2 * c0 + 1ll * P * P) % P * t % P
            );
        }
    }
};
Tuple res, a[MAX_N][MAX_N];

void solve(int z) {
    res = Tuple(1);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] = Tuple();
        }
    }
    for (int i = 1; i <= M; i ++) {
        int t = e[i].z / z % 3;
        Tuple et(t == 0, t == 1, t == 2);
        int x = e[i].x, y = e[i].y;
        a[x][x] = a[x][x] + et;
        a[x][y] = a[x][y] - et;
        a[y][x] = a[y][x] - et;
        a[y][y] = a[y][y] + et;
    }
    for (int i = 1, k; i < N; i ++) {
        for (k = i; k < N && a[k][i].is_same(); k ++);
        if (k >= N) {
            for (k = i; k < N && a[k][i].is_zero(); k ++);
            if (k >= N) {
                res = Tuple();
                return;
            }
        }
        if (k != i) {
            res = Tuple() - res;
            for (int j = N - 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        res = res * a[i][i];
        Tuple t = a[i][i].inv();
        Tuple tt = a[i][i] * t;
        for (int j = N - 1; j >= i; j --) {
            a[i][j] = a[i][j] * t;
        }
        for (k = i + 1; k < N; k ++) {
            t = Tuple() - a[k][i];
            for (int j = N - 1; j >= i; j --) {
                a[k][j] = a[k][j] + a[i][j] * t;
            }
        }
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
        Z = Z < e[i].z ? e[i].z : Z;
    }
    for (int z = 1; z <= Z; z *= 3) {
        solve(z);
        ans = (ans + (res.c1 + res.c2 * 2ll) * z) % P;
    }
    printf("%d\n", ans);
    return 0;
}