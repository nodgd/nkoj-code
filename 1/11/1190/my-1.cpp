#include <cstdio>

using namespace std;

const int MAX_A = 20000000 + 5;

bool have[MAX_A];

int main() {
    int n, m, x, y;
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++) {
        scanf("%d", &x);
        have[x] = true;
    }
    int ans = 0;
    for (int i = 1; i <= m ; i ++) {
        scanf("%d%d", &x, &y);
        ans += have[x] ? x * y : 0;
    }
    printf("%d\n", ans);
    return 0;
}