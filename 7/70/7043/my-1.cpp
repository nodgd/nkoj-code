#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 30 + 5;
const int MAX_M = 435 + 5;
const int MAX_Z = 152501 + 5;
const int P = 119 << 23 | 1;

int N, M, Z, ans;
struct Edge {
    int x, y, z;
} e[MAX_M];
int fath[MAX_N], id[MAX_N];
int a[MAX_N][MAX_N];

char is_prime[MAX_Z];
int pn, prime[MAX_Z / 5];
int phi[MAX_Z];
vector<int> ei[MAX_Z];
bitset<MAX_M> es[MAX_Z];
unordered_map<bitset<MAX_M>, int> ans_table;

void init_phi() {
    for (int i = 2; i <= Z; i ++) {
        is_prime[i] = 1;
    }
    phi[1] = 1;
    for (int i = 2; i <= Z; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            phi[i] = i - 1;
        }
        for (int j = 1, k; j <= pn && (k = i * prime[j]) <= Z; j ++) {
            is_prime[k] = 0;
            if (i % prime[j]) {
                phi[k] = phi[i] * (prime[j] - 1);
            } else {
                phi[k] = phi[i] * prime[j];
                break;
            }
        }
    }
}

int get_fath(int u) {
    return u == fath[u] ? u : fath[u] = get_fath(fath[u]);
}
int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        c = b & 1 ? 1ll * c * a % P : c;
        a = 1ll * a * a % P;
    }
    return c;
}
int solve(const vector<int> &ej , int I, const bitset<MAX_M> &es) {
    if (ej.size() < N - 1) {
        return 0;
    }
    if (ans_table.count(es)) {
        return ans_table[es];
    }
    int X = e[I].x, Y = e[I].y;
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    fath[X] = Y;
    int cnt = 2;
    for (int i: ej) {
        int x = get_fath(e[i].x);
        int y = get_fath(e[i].y);
        if (x != y) {
            fath[x] = y;
            if (++ cnt == N) {
                break;
            }
        }
    }
    if (cnt < N) {
        ans_table[es] = 0;
        return 0;
    }
    for (int i = 1, k = 0; i <= N; i ++) {
        id[i] = i == X || i == Y ? 0 : ++ k;
    }
    int n = N - 2;
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            a[i][j] = 0;
        }
    }
    for (int i: ej) {
        if (i != I) {
            int x = id[e[i].x], y = id[e[i].y];
            a[x][x] ++;
            a[x][y] --;
            a[y][x] --;
            a[y][y] ++;
        }
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            a[i][j] += a[i][j] < 0 ? P : 0;
        }
    }
    int res = 1;
    for (int i = 1, k; i <= n; i ++) {
        for (k = i; k <= n && !a[k][i]; k ++);
        if (k > n) {
            ans_table[es] = 0;
            return 0;
        }
        if (k != i) {
            for (int j = n; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        res = 1ll * res * a[i][i] % P;
        int t = power_mod(a[i][i], P - 2);
        for (int j = n; j >= i; j --) {
            a[i][j] = 1ll * a[i][j] * t % P;
        }
        for (k = i + 1; k <= n; k ++) {
            if (a[k][i]) {
                t = P - a[k][i];
                for (int j = n; j >= i; j --) {
                    a[k][j] = (a[k][j] + 1ll * a[i][j] * t) % P;
                }
            }
        }
    }
    ans_table[es] = res;
    return res;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
        int z = e[i].z;
        Z = Z < z ? z : Z;
        for (int k = 1; k * k <= z; k ++) {
            if (z % k == 0) {
                ei[k].push_back(i);
                if (k * k < z) {
                    ei[z / k].push_back(i);
                }
            }
        }
    }
    init_phi();
    for (int z = 1; z <= Z; z ++) {
        bitset<MAX_M> es;
        for (int i: ei[z]) {
            es[i] = 1;
        }
        int sum_res = 0;
        for (int i: ei[z]) {
            es[i] = 0;
            int res = solve(ei[z], i, es);
            es[i] = 1;
            sum_res = (sum_res + 1ll * res * e[i].z) % P;
        }
        ans = (ans + 1ll * phi[z] * sum_res) % P;
    }
    printf("%d\n", ans);
    return 0;
}