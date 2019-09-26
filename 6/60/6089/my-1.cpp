#include <iostream>

using namespace std;

int main() {
    long long n, k, ans = 0;
    cin >> n >> k;
    while (n > 0) {
        ans += n % k + 1;
        n /= k;
    }
    cout << ans << endl;
    return 0;
}