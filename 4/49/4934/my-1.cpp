#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;
const int MAX_M = 1000 + 5;
const int P = 31011;
const int P1 = 1000000007;

int N, M, ans;
struct Edge {
    int x, y, z, f;
    bool operator < (const Edge &e) const {
        return z < e.z;
    }
} e[MAX_M];
int fath[MAX_N], id[MAX_N];
int n, a[MAX_N][MAX_N];

int get_fath(int u) {
    return u == fath[u] ? u : fath[u] = get_fath(fath[u]);
}
int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P1 : c;
        a = 1ll * a * a % P1;
    }
    return c;
}
void create_matrix(int l, int r) {
    // printf("l=%d, r=%d\n", l, r);
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= M; i ++) {
        if ((i < l || i > r) && e[i].f) {
            fath[get_fath(e[i].x)] = get_fath(e[i].y);
        }
    }
    n = 0;
    for (int i = 1; i <= N; i ++) {
        if (get_fath(i) == i) {
            id[i] = ++ n;
        }
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            a[i][j] = 0;
        }
    }
    for (int i = l; i <= r; i ++) {
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (x != y) {
            x = id[x], y = id[y];
            a[x][x] ++;
            a[x][y] --;
            a[y][x] --;
            a[y][y] ++;
        }
    }
}
int gauss_det() {
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            a[i][j] += a[i][j] < 0 ? P1 : 0;
        }
    }
    int res = 1;
    for (int i = 1, k; i < n; i ++) {
        for (k = i; k < n && !a[k][i]; k ++);
        if (k >= n) {
            return 0;
        }
        if (i != k) {
            res = P1 - res;
            for (int j = n - 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        res = 1ll * res * a[i][i] % P1;
        int t = power_mod(a[i][i], P1 - 2);
        for (int j = n - 1; j >= i; j --) {
            a[i][j] = 1ll * a[i][j] * t % P1;
        }
        for (k = i + 1; k < n; k ++) {
            if (a[k][i]) {
                t = P1 - a[k][i];
                for (int j = n - 1; j >= i; j --) {
                    a[k][j] = (a[k][j] + 1ll * a[i][j] * t) % P1;
                }
            }
        }
    }
    // printf("res = %d\n", res);
    return res;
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
    int cnt = 1;
    for (int i = 1; i <= M; i ++) {
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (x != y) {
            fath[x] = y;
            e[i].f = 1;
            if (++ cnt == N) {
                break;
            }
        }
    }
    if (cnt < N) {
        printf("0\n");
        return 0;
    }
    ans = 1;
    for (int i = 1, ii; i <= M; i = ii) {
        for (ii = i, cnt = 0; ii <= M && e[ii].z == e[i].z; ii ++) {
            cnt += e[ii].f;
        }
        if (cnt) {
            create_matrix(i, ii - 1);
            ans = ans * gauss_det() % P;
        }
    }
    printf("%d\n", ans);
    return 0;
}