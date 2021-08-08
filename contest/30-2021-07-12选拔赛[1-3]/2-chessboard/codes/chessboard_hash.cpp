#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;
const int MAX_N = 3000 + 5;
const int MAX_N2 = 3000 * 3000 + 5;
const int P = 19260817;

int N, M;
char a[MAX_N][MAX_N];
u64 v[MAX_N2], r[MAX_N], c[MAX_N], hval[MAX_N2];
int hn, hlast[P + 5], hnext[MAX_N2];

void hash_push(u64 x) {
    int x_ = x % P;
    for (int j = hlast[x_]; j; j = hnext[j]) {
        if (hval[j] == x) return;
    }
    hval[++ hn] = x, hnext[hn] = hlast[x_], hlast[x_] = hn;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
        for (int j = 1; j <= M; j ++) {
            if (a[i][j] == '.') continue;
            u64 x = rand();
            x = x << 15 ^ rand();
            x = x << 15 ^ rand();
            x = x << 15 ^ rand();
            x = x << 15 ^ rand();
            v[(i - 1) * M + j] = x;
            r[i] ^= x, c[j] ^= x;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            u64 x = v[(i - 1) * M + j] ^ r[i] ^ c[j];
            hash_push(x);
        }
    }
    printf("%d\n", hn);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}