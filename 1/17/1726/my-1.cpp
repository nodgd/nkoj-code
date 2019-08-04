#include <iostream>
using namespace std;
int main() {
    int m, a, b, ans;
    cin >> m >> a >> b;
    ans = m;
    for (int x = 1; a * x <= m - b; x ++) {
        int temp = (m - a * x) % b;
        if (ans > temp) {
            ans = temp;
        }
        if (a * x % b == 0) {
            break;
        }
    }
    cout << ans << endl;
    return 0;
}