#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int N, M, ans, c[MAX_N], a[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    for (int i = 0; i <= N; i ++) {
        c[i] = 1;
    }
    for (int j = 1; j < M; j ++) {
        for (int i = 1; i <= N; i ++) {
            c[i] += c[i - 1], c[i] -= c[i] >= P ? P : 0;
        }
    }
    for (int i = M; i <= N; i ++) {
        ans = (ans + 1ll * c[i - M] * a[i]) % P;
    }
    printf("%d\n", ans);
    return 0;
}