#include <cstdio>
#include <cstring>

const int MAX_N = 500 + 5;
const int INF = 999999999;

int n;
int a[MAX_N];
int f[MAX_N];

int main() {
    scanf("%d", &n);
    for(int i = 1; i <= n; i ++) {
        scanf("%d", &a[i]);
    }
    for(int i = 1; i <= n + 1; i ++) {
        f[i] = 1;
        for (int j = i - 1; j >= 1; j --) {
            if (a[i] <= a[j] && f[i] < f[j] + 1) {
                f[i] = f[j] + 1;
            }
        }
    }
    printf("%d\n", f[n + 1] - 1);
    a[n + 1] = INF;
    for (int i = 1; i <= n + 1; i ++) {
        f[i] = 1;
        for (int j = i - 1; j >= 1; j --) {
            if (a[i] > a[j] && f[i] < f[j] + 1) {
                f[i] = f[j] + 1;
            }
        }
    }
    printf("%d\n", f[n + 1] - 1);
    return 0;
}