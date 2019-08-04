#include <iostream>

using namespace std;

int main() {
    int n;
    long long fac = 1, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        fac *= i;
        ans += fac;
    }
    cout << ans << endl;
    return 0;
}