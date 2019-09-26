#include <iostream>

using namespace std;

int n, m, a[10000 + 5], b, ans;

int main() {
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> a[i];
    }
    cin >> m;
    for (int j = 1; j <= m; j ++) {
        ans = 0;
        for (int i = 1; i <= n; i ++) {
            cin >> b;
            if (a[i] < b) {
                ans += b - a[i];
            } else {
                ans += a[i] - b;
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}