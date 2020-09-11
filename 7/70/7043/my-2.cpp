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
vector<int> ei[MAX_Z];

char is_prime[MAX_Z];
int pn, prime[MAX_Z / 5];
int phi[MAX_Z];

int fath[MAX_N], id[MAX_N];
struct Pair{
    int x, y;   //x: cnt, y: sum
    Pair(int x_ = 0, int y_ = 0) : x(x_), y(y_) {}
    inline Pair operator + (const Pair &b) const {
        return Pair(
            x + b.x - (x + b.x >= P ? P : 0), 
            y + b.y - (y + b.y >= P ? P : 0)
        );
    }
    inline Pair operator * (const Pair &b) const {
        return Pair(
            1ll * x * b.x % P,
            (1ll * x * b.y + 1ll * y * b.x) % P
        );
    }
} a[MAX_N][MAX_N];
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
int solve(const vector<int> &ej) {
    if (ej.size() < N - 1) {
        return 0;
    }
    bitset<MAX_M> es;
    for (int i: ej) {
        es[i] = 1;
    }
    if (ans_table.count(es)) {
        return ans_table[es];
    }
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    int cnt = 1;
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
    if (cnt < 0) {
        ans_table[es] = 0;
        return 0;
    }
    for (int i = 1; i < N; i ++) {
        for (int j = 1; j < N; j ++) {
            a[i][j].x = a[i][j].y = 0;
        }
    }
    for (int i: ej) {
        int x = e[i].x, y = e[i].y, z = e[i].z;
        a[x][x] = a[x][x] + Pair(1, z);
        a[x][y] = a[x][y] + Pair(P - 1, P - z);
        a[y][x] = a[y][x] + Pair(P - 1, P - z);
        a[y][y] = a[y][y] + Pair(1, z);
    }
    Pair res(1, 0), t;
    for (int i = 1, k; i < N; i ++) {
        for (k = i; k < N && !a[k][i].x; k ++);
        if (k >= N) {
            ans_table[es] = 0;
            return 0;
        }
        if (k != i) {
            for (int j = N - 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
            res = res * Pair(P - 1, 0);
        }
        res = res * a[i][i];
        t.x = power_mod(a[i][i].x, P - 2);
        t.y = 1ll * t.x * t.x % P * (P - a[i][i].y) % P;
        for (int j = N - 1; j >= i; j --) {
            a[i][j] = a[i][j] * t;
        }
        for (k = i + 1; k < N; k ++) {
            if ((t = a[k][i]).x) {
                t.x = P - t.x, t.y = P - t.y;
                for (int j = N - 1; j >= i; j --) {
                    a[k][j] = a[k][j] + a[i][j] * t;
                }
            }
        }
    }
    ans_table[es] = res.y;
    return res.y;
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
        int res = solve(ei[z]);
        ans = (ans + 1ll * phi[z] * res) % P;
    }
    printf("%d\n", ans);
    return 0;
}