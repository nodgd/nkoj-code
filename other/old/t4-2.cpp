#include <cstdio>

using namespace std;

const int MAX_N = 5000 + 5;

int f[MAX_N];

int main() {
    int n;
    scanf("%d", &n);
    f[0] = 1;
    for (int i = 1; i <= n; i ++) {
        for (int k = 0, c = 1; k <= i - 1; k ++) {
            f[i] += c * f[i - 1 - k];
            c = c * (i - 1 - k) / (k + 1);
        }
    }
    printf("%d\n", f[n]);
    return 0;
}