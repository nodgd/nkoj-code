#include <cstdio>

const int MAX_N = 10000 + 5;
const int INF = 999999999;

int N;
int a[MAX_N];
int f1[MAX_N], f2[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        f1[i] = INF;
        if (f1[i] > f1[i - 1] + a[i]) {
            f1[i] = f1[i - 1] + a[i];
        }
        if (f1[i] > f2[i - 1] + a[i]) {
            f1[i] = f2[i - 1] + a[i];
        }
        f2[i] = f1[i];
        if (f2[i] > f1[i - 1]) {
            f2[i] = f1[i - 1];
        }
        if (i >= 2 && f2[i] > f1[i - 2]) {
            f2[i] = f1[i - 2];
        }
    }
    printf("%d\n", f2[N]);
    return 0;
}