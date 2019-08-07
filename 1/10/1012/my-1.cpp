#include <cstdio>

const int MAX_N = 100000 + 5;

int N;
int a[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    int M = 0;
    for (int i = 1; i <= N; i ++) {
        if (i == 1 || a[i] != a[i - 1]) {
            M ++;
            a[M] = a[i];
        }
    }
    int ans = 0;
    for (int i = 1; i <= M; i ++) {
        if (i == 1 || i == M || (a[i - 1] < a[i] && a[i] > a[i + 1]) || (a[i - 1] > a[i] && a[i] < a[i + 1])) {
            ans ++;
        }
    }
    if (ans > 2) {
        printf("%d\n", N - ans);
    } else {
        printf("not exists\n");
    }
    return 0;
}