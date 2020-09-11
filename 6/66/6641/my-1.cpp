#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 60 + 5;
const int MAX_M = 3000 + 5;
const int MAX_Z = 1000000 + 5;
const int P = 1000000007;

int N, M, Z;
struct Edge {
    int x, y, z;
} e[MAX_M];

char is_prime[MAX_Z];
int pn, prime[MAX_Z / 10];
int phi[MAX_Z];
vector<int> ei[MAX_Z];

int ans, fath[MAX_N], a[MAX_N][MAX_N];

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
    int rt = get_fath(1);
    for (int i = 1; i <= N; i ++) {
        if (get_fath(i) != rt) {
            return 0;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            a[i][j] = 0;
        }
    }
    for (int i: ej) {
        int x = e[i].x, y = e[i].y;
        a[x][x] ++;
        a[x][y] --;
        a[y][x] --;
        a[y][y] ++;
    }
    int res = 1;
    for (int i = 1, k; i < N; i ++) {
        for (k = i; k < N && !a[k][i]; k ++);
        if (k > N) {
            return 0;
        }
        if (k != i) {
            for (int j = N - 1; j >= i; j --) {
                swap(a[i][j], a[k][j]);
            }
        }
        res = 1ll * res * a[i][i] % P;
        int t = power_mod(a[i][i], P - 2);
        for (int j = N - 1; j >= i; j --) {
            a[i][j] = 1ll * a[i][j] * t % P;
        }
        for (k = i + 1; k < N; k ++){
            if (t = a[k][i]) {
                for (int j = N - 1; j >= i; j --) {
                    a[k][j] = (a[k][j] - 1ll * a[i][j] * t) % P;
                }
            }
        }
    }
    res += res < 0 ? P : 0;
    return res;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].z);
        if (e[i].x == e[i].y) {
            i --; M --;
        } else {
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
    }
    init_phi();
    for (int z = 1; z <= Z; z ++) {
        ans = (ans + 1ll * phi[z] * solve(ei[z])) % P;
    }
    printf("%d\n", ans);
    return 0;
}