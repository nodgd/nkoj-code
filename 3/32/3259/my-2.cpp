#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int INF32 = 1e9;
const int CLOCK_LIMIT = 1960;

int N, K, a[MAX_N], ai[MAX_N], f[MAX_N];

bool cmp_by_a(int i, int j) {
    return a[i] < a[j];
}

void update_one(int i) {
    register int* ai = a + i;
    register int* aij = a + N;
    register int* fj = f + N - i;
    while (aij != ai) {
        *fj = *fj < *aij - *ai ? *aij - *ai : *fj;
        -- aij, -- fj;
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        f[i] = -INF32;
        ai[i] = i;
    }
    sort(ai + 1, ai + 1 + N, cmp_by_a);
    for (int k = 1; k <= N + 1 >> 1; k ++) {
        if (clock() > CLOCK_LIMIT) {
            break;
        }
        update_one(ai[k]);
        update_one(k);
    }
    for (int i = 1; i < N; i ++) {
        printf("%d\n", f[i]);
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}