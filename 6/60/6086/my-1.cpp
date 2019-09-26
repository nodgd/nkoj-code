#include <iostream>

using namespace std;

int main() {
    int n, a, b, sa = 0, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> a >> b;
        sa += a;
        if (ans < sa + b) {
            ans = sa + b;
        }
    }
    cout << ans << endl;
    return 0;
}