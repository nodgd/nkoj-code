#include <cstdio>

const int MAX_K = 3000 + 5;
const int INF = 999999999;

int K;
int a[MAX_K], sa[MAX_K];

int main() {
    scanf("%d", &K);
    for (int i = 1; i <= K; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= K; i ++) {
        sa[i] = sa[i - 1] + a[i];
    }
    int ans = - INF;
    for (int i = 1, minS = 0; i <= K; i ++) {
        if (ans < sa[i] - minS) {
            ans = sa[i] - minS;
        }
        if (minS > sa[i]) {
            minS = sa[i];
        }
    }
    printf("%d\n", ans);
    return 0;
}