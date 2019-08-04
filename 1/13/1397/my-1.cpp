#include <cstdio>

using namespace std;

int main() {
    int h, k, ans;
    scanf("%d%d", &h, &k);
    ans = k + 1;
    for (int i = 1; i <= h; i ++) {
        ans *= 2;
    }
    printf("%d\n", ans);
    return 0;
}