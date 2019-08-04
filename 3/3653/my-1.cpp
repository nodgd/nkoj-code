#include <iostream>

using namespace std;

int main() {
    int n, a, s = 0, ans = 0, first[7] = {0, -1, -1, -1, -1, -1, -1};
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> a;
        s = (s + a) % 7;
        if (first[s] != -1) {
            ans = ans < i - first[s] ? i - first[s] : ans;
        } else {
            first[s] = i;
        }
    }
    cout << ans << endl;
    return 0;
}