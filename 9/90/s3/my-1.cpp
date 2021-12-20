#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 200000 + 5;
const int MAX_M = 5000 + 5;

int N, M;
int a[MAX_N], b[MAX_N];
int ca[MAX_M], cb[MAX_M];
i64 f[MAX_M << 1];


int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &a[i], &b[i]);
        ca[a[i]] ++, cb[b[i]] ++;
    }
    for (int i = 0; i <= M; i ++) {
        for (int j = 0; j <= M; j ++) {
            f[i + j] += 1ll * ca[i] * ca[j];
            f[i + j + 1] -= 1ll * cb[i] * cb[j];
        }
    }
    for (int i = 0; i <= M << 1; i ++) {
        if (i) f[i] += f[i - 1];
        printf("%lld\n", f[i]);
    }
    return 0;
}