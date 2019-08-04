#include <iostream>
using namespace std;
int main() {
    int m, n, a, b, c, ans = 0;
    cin >> m >> n >> a >> b >> c;
    for (int x = 1; x <= n - 2 && a * x < m; x ++)
        for (int y = 1; y <= n - 1 - x && a * x + b * y < m; y ++)
            if (a * x + b * y + c * (n - x - y) == m)
                ans ++;
    cout << ans << endl;
    return 0;
}