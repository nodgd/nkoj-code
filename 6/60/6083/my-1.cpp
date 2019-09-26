#include <iostream>

using namespace std;

int main() {
    int n, x, y, ans = 999;
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> x >> y;
        if (ans > 8 - y) {
            ans = 8 - y;
        }
    }
    cout << ans << endl;
}