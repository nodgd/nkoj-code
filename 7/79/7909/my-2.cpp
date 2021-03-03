#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 135;
const int P = 1000000007;

int M, N, ans;
int f[MAX_N];

inline void update(int i, const int n) {
    register int *fj = f + i;
    register int *fk = f;
    for (; fj - f <= n; fj += 8, fk += 8) {
        *(fj + 0) += *(fk + 0), *(fj + 0) -= *(fj + 0) >= P ? P : 0;
        *(fj + 1) += *(fk + 1), *(fj + 1) -= *(fj + 1) >= P ? P : 0;
        *(fj + 2) += *(fk + 2), *(fj + 2) -= *(fj + 2) >= P ? P : 0;
        *(fj + 3) += *(fk + 3), *(fj + 3) -= *(fj + 3) >= P ? P : 0;
        *(fj + 4) += *(fk + 4), *(fj + 4) -= *(fj + 4) >= P ? P : 0;
        *(fj + 5) += *(fk + 5), *(fj + 5) -= *(fj + 5) >= P ? P : 0;
        *(fj + 6) += *(fk + 6), *(fj + 6) -= *(fj + 6) >= P ? P : 0;
        *(fj + 7) += *(fk + 7), *(fj + 7) -= *(fj + 7) >= P ? P : 0;
    }
}
int main() {
    scanf("%d%d", &M, &N);
    f[0] = 1;
    for (int i = 1; i <= M && i * (i + 1) >> 1 <= N; i ++) {
        int n = N - (i * (i + 1) >> 1);
        if (i > 1) update(i - 1, n);
        update(i, n);
        ans += f[n], ans -= ans >= P ? P : 0;
    }
    printf("%d\n", ans);
    return 0;
}