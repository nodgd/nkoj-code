#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;
const int MAX_N = 3000 + 5;
const int MAX_N2 = 3000 * 3000 + 5;

int N, M, ans;
char a[MAX_N][MAX_N];
u64 v[MAX_N2], r[MAX_N], c[MAX_N];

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
            v[(i - 1) * M + j] ^= r[i] ^ c[j];
        }
    }
    sort(v + 1, v + 1 + N * M);
    ans = 1;
    for (int i = 2; i <= N * M; i ++) {
        ans += v[i] != v[i - 1];
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}