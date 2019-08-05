#include <iostream>

using namespace std;

int main() {
    int n, a, s = 0;
    long long ans = 0;
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> a;
        s += a;
        ans += s >= 0 ? s : -s;
    }
    cout << ans << endl;
    return 0;
}