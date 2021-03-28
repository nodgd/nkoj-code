#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, M, A, B, f[MAX_N];
long long ans;
int pc[MAX_N], pb[MAX_N], pbn[MAX_N];
int Tb, gb[MAX_N], kb[MAX_N], sb[MAX_N];
int Tbn, gbn[MAX_N], kbn[MAX_N], sbn[MAX_N];

int main() {
    scanf("%d%d%d%d", &N, &M, &A, &B);
    for (int i = 1; i < M; i ++) pc[i] = pc[i >> 1] ^ (i & 1);
    for (int i = pb[0] = 1; i <= N || i < M; i ++) pb[i] = 1ll * pb[i - 1] * B % M;
    for (int i = pbn[0] = 1; i <= N || i < M; i ++) pbn[i] = 1ll * pbn[i - 1] * pb[N] % M;
    for (Tb = 1; pb[Tb] != 1; Tb ++);
    for (int i = 1; i < M; i ++) {
        if (gb[i]) continue;
        int j = i, k = 0, s = 0;
        do gb[j] = i, kb[j] = k ++, sb[j] = s += pc[j];
        while ((j = 1ll * j * pb[1] % M) != i);
    }
    for (Tbn = 1; pbn[Tbn] != 1; Tbn ++);
    for (int i = 1; i < M; i ++) {
        if (gbn[i]) continue;
        int j = i, k = 0, s = 0;
        do gbn[j] = i, kbn[j] = k ++, sbn[j] = s += pc[j];
        while ((j = 1ll * j * pbn[1] % M) != i);
    }
    for (int i = 0; i + 1 < N; i ++) {
        int x = 1ll * A * pbn[i] * pb[i] % M;
        int y = 1ll * A * pbn[i] * pb[N - 1] % M;
        int z = 1ll * x * pb[Tb - 1 - kb[x]] % M;
        int s = sb[y] - sb[x] + (N - i - kb[y] + kb[x]) / Tb * sb[z];
        f[i] += N - i - 1 - s;
    }
    for (int i = 1; i < N; i ++) {
        int x = 1ll * A * pbn[M - 2] * pb[i] % M;
        int y = 1ll * A * pbn[i - 1] * pb[i] % M;
        int z = 1ll * x * pbn[Tbn - 1 - kbn[x]] % M;
        int s = sbn[y] - sbn[x] + (i - kbn[y] + kbn[x]) / Tbn * sbn[z];
        f[i] += s;
    }
    ans = N * (N - 1ll) * (N - 2ll) / 6;
    for (int i = 0; i < N; i ++) ans -= f[i] * (f[i] - 1ll) >> 1;
    printf("%lld\n", ans);
    return 0;
}