#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_M = 500 + 5;
const int P = 1000000007;
const int P1 = P - 1 >> 1;

int N, M;
struct Edge {
    int x, y, z;
    bool operator < (const Edge &e) const {
        return x < e.x;
    }
} e[MAX_M];
int fath[MAX_N];
int a[MAX_N][MAX_N], b[MAX_N][MAX_N];

int get_fath(int u) {
    return u == fath[u] ? u : fath[u] = get_fath(fath[u]);
}
int power_mod(int a, int b, int p) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % p : c;
        a = 1ll * a * a % p;
    }
    return c;
}
void init_matrix(int X) {
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] = 0;
        }
    }
    for (int i = 1; i <= M && e[i].x <= X; i ++) {
        int y = e[i].y, z = e[i].z;
        a[y][y] ++;
        a[y][z] --;
        a[z][y] --;
        a[z][z] ++;
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            b[i][j] = a[i][j] & 1;
            a[i][j] += a[i][j] < 0 ? P1 : 0;
        }
    }
}
int gauss_1() {
    int res = 1;
    for (int i = 1, k; i < N; i ++) {
        for (k = i; k < N && !a[k][i]; k ++);
        if (k == N) {
            return 0;
        }
        if (k != i) {
            res = P1 - res;
            for (int j = N - 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        res = 1ll * res * a[i][i] % P1;
        int t = power_mod(a[i][i], P1 - 2, P1);
        for (int j = N - 1; j >= i; j --) {
            a[i][j] = 1ll * a[i][j] * t % P1;
        }
        for (k = i + 1; k < N; k ++) {
            if (a[k][i]) {
                t = P1 - a[k][i];
                for (int j = N - 1; j >= i; j --) {
                    a[k][j] = (a[k][j] + 1ll * a[i][j] * t) % P1;
                }
            }
        }
    }
    return res;
}
int gauss_2() {
    for (int i = 1, k; i < N; i ++) {
        for (k = i; k < N && !b[k][i]; k ++);
        if (k == N) {
            return 0;
        }
        if (i != k) {
            for (int j = N - 1; j >= i; j --) {
                swap(b[i][j], b[k][j]);
            }
        }
        for (k = i + 1; k < N; k ++) {
            if (b[k][i]) {
                for (int j = N - 1; j >= i; j --) {
                    b[k][j] ^= b[i][j];
                }
            }
        }
    }
    return 1;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
    }
    sort(e + 1, e + 1 + M);
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    int x = -1, f = 0, ans = 1;
    for (int i = 1, cnt = 1; i <= M; i ++) {
        int y = get_fath(e[i].y);
        int z = get_fath(e[i].z);
        if (y != z) {
            fath[y] = z;
            cnt ++;
        }
        if (cnt == N && e[i].x != x) {
            init_matrix(x = e[i].x);
            int f1 = gauss_1();
            int f2 = gauss_2();
            int f0 = f1 + (f1 & 1 ^ f2) * P1;
            ans = 1ll * ans * power_mod(x, f0 - f + P - 1, P) % P;
            printf("x=%d, f=%d, f0=%d, ans=%d\n", x, f, f0, ans);
            f = f0;
        }
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}