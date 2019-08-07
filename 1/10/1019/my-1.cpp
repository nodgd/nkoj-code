#include <cstdio>

const int MAX_N = 100 + 5;

int N, A;
int a[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    A = 0;
    for (int i = 1; i <= N; i ++) {
        A += a[i];
    }
    A /= N;
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        if (a[i] != A) {
            ans ++;
        }
        a[i + 1] += a[i] - A;
        a[i] = A;
    }
    printf("%d\n", ans);
    return 0;
}