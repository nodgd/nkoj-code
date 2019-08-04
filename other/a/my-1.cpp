#include <cstdio>

using namespace std;

int main() {
    int n, ans = 1;
    scanf("%d", &n);
    for (int i = 2; i <= n; i ++) {
        for (int j = 1; j <= i - 1; j ++) {
            ans += (j - 1) * (i - j - 1) + 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}