#include <iostream>

using namespace std;

int shut(int a, int b, int c) {
    if (a < 0 && b < 0 && c < 0) {
        return 0;
    }
    if (a >= b && a >= c) {
        return a;
    }
    if (b >= a && b >= c) {
        return b;
    }
    return c;
}

int main() {
    int n, a, b, c, ans;
    cin >> n;
    ans = -10 * n;
    for (int i = 1; i <= n; i ++) {
        cin >> a >> b >> c;
        ans += shut(a, b, c);
    }
    if (ans < 0) {
        cout << "Clever He" << endl;
    } else {
        cout << ans << endl;
    }
    return 0;
}