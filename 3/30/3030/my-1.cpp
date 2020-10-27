#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int D = 25;
const int MAX_D = 50 + 5;
const int INF32 = 1e9;

int N, K, co[MAX_D];
int f[MAX_N][MAX_D], fin[MAX_N];

char is_prime[MAX_N];
int pn, prime[MAX_N];
int phi[MAX_N], hei[MAX_N], trs[MAX_N], trb[MAX_N];

void init_tree() {
    for (int i = 2; i <= N; i ++) {
        is_prime[i] = 1;
    }
    phi[1] = 1;
    for (int i = 2; i <= N; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            phi[i] = i - 1;
        }
        for (int j = 1; j <= pn && i * prime[j] <= N; j ++) {
            is_prime[i * prime[j]] = 0;
            if (i % prime[j]) {
                phi[i * prime[j]] = phi[i] * (prime[j] - 1);
            } else {
                phi[i * prime[j]] = phi[i] * prime[j];
                break;
            }
        }
    }
    for (int i = N; i >= 2; i --) {
        int fa = phi[i];
        hei[fa] = max(hei[fa], hei[i] + 1);
        trb[i] = trs[fa];
        trs[fa] = i;
    }
}

void dp(int u)  {
    for (int v = trs[u]; v; v = trb[v]) {
        dp(v);
    }
    fin[u] = INF32;
    for (int j = 0; j <= K; j ++) {
        int fuj = co[j], md = INF32;
        for (int v = trs[u]; v; v = trb[v]) {
            int x = min(j < K ? f[v][D + j + 1] : INF32, fin[v]);
            int y = f[v][D - j + 1];
            fuj += x;
            md = min(md, y - x);
        }
        f[u][D - j] = fuj + md;
        f[u][D + j] = fuj;
        fin[u] = min(fin[u], f[u][D - j]);
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 0; i <= 30; i ++) {
        scanf("%d", &co[i]);
    }
    init_tree();
    K = hei[1];
    // printf("K=%d\n", K);
    dp(1);
    printf("%d\n", fin[1]);
    return 0;
}