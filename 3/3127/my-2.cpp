#include <cstdio>

using namespace std;

const int MAX_N = 30 + 5;

int main() {
    int n;
    scanf("%d", &n);
    static int f[MAX_N] = {1, 1, 2, 4};
    for (int i = 4; i <= n; i ++) {
        f[i] = f[i - 1] + f[i - 2] + f[i - 3] + f[i - 4];
    }
    printf("%d\n", f[n]);
    return 0;
}