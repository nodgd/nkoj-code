#include <cstdio>

const int MAX_N = 100 + 5;
const int INF = 999999999;

int f[MAX_N];

int main() {
    int n;
    for(int i = 1; i <= 10; i ++) {
        scanf("%d", &f[i]);
    }
    scanf("%d", &n);
    for(int i = 1; i <= n; i ++) {
        int t = i <= 10 ? f[i] : INF;
        for(int j = 1; j <= i - j; j ++) {
            t = t > f[j] + f[i - j] ? f[j] + f[i - j] : t;
        }
        f[i] = t;
    }
    printf("%d\n", f[n]);
    return 0;
}