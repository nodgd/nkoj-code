#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef pair<int,int> p32;
const int MAX_N = 1000000 + 5;
const int MAX_K = 100000 + 5;

int N, K;
p32 cv[MAX_N];
i64 f[MAX_K];

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &cv[i].first, &cv[i].second);
    }
    sort(cv + 1, cv + 1 + N);
    for (int i = 1; i <= N; i ++) {
        int c = cv[i].first, v = cv[i].second;
        for (int j = K; j >= c; j --) {
            f[j] = max(f[j], f[j - c] + v);
        }
        if (c != cv[i + 1].first) {
            printf("c=%d\n", c);
            for (int i = 1; i <= K; i ++) {
                printf("f[%d]=%lld\n", i, f[i]);
            }
            printf("\n\n");
        }
    }
    for (int i = 1; i <= K; i ++) {
        printf("%lld\n", f[i]);
    }
    return 0;
}