#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int P = 998244353;

int N, Q;
int fath[MAX_N];
vector<int> son[MAX_N];
int w[MAX_N], f[MAX_N];
vector<int> g[MAX_N];

int power_mod(int a, int b) {
    int c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = 1ll * c * a % P;
        a = 1ll * a * a % P;
    }
    return c;
}

void poly_mul(vector<int> &a, int b1) {
    int n = a.size(), b0 = P + 1 - b1;
    a.push_back(0);
    for (int i = n; i > 0; i --) {
        a[i] = (1ll * a[i - 1] * b1 + 1ll * a[i] * b0) % P;
    }
    a[0] = 1ll * a[0] * b0 % P;
}
void poly_div(vector<int> &a, int b1) {
    int n = a.size() - 1;
    if (b1 == 1) {
        for (int i = 0; i < n; i ++) {
            a[i] = a[i + 1];
        }
        a.pop_back();
    } else {
        int b0_ = power_mod(P + 1 - b1, P - 2);
        int b1_ = 1ll * (P - b1) * b0_ % P;
        a[0] = 1ll * a[0] * b0_ % P;
        for (int i = 1; i <= n; i ++) {
            a[i] = (1ll * a[i] * b0_ + 1ll * a[i - 1] * b1_) % P;
        }
        a.pop_back();
    }
}
int poly_sum(vector<int> &a) {
    int n = a.size();
    long long res = 0;
    assert(~n & 1);
    for (int i = n >> 1; i < n; i ++) {
        res += a[i];
    }
    return res % P;
}

void dp(int u) {
    g[u].push_back(1);
    poly_mul(g[u], w[u]);
    for (int v: son[u]) {
        dp(v);
        poly_mul(g[u], f[v]);
    }
    f[u] = poly_sum(g[u]);
}

int main() {
    scanf("%d%d", &N, &Q);
    for (int i = 2; i <= N; i ++) {
        scanf("%d", &fath[i]);
        son[fath[i]].push_back(i);
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &w[i]);
    }
    dp(1);
    printf("%d\n", f[1]);

    for (int i = 1; i <= Q; i ++) {
        int u, val;
        scanf("%d%d", &u, &val);
        poly_div(g[u], w[u]);
        w[u] = val;
        for (; u; u = fath[u]) {
            if (fath[u]) {
                poly_div(g[fath[u]], f[u]);
            }
            poly_mul(g[u], val);
            val = f[u] = poly_sum(g[u]);
        }
        printf("%d\n", f[1]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}