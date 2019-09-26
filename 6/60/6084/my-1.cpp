#include <iostream>

using namespace std;

int main() {
    int n, m, p, x, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> m;
        for (int j = 1; j <= m; j ++) {
            cin >> p;
            for (int k = 1; k <= p; k ++) {
                cin >> x;
                ans += x;
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}