#include <iostream>

using namespace std;

int main() {
    int n;
    string a;
    cin >> n >> a;
    a += 'A';
    int ans = 0;
    for (int i = 1; i < n; i ++) {
        if (a[i] != a[i - 1] && a[i] != a[i + 1]) {
            ans ++;
            a[i] = a[i - 1];
        }
    }
    for (int i = 0; i < n; i ++) {
        if (a[i] != a[i + 1]) {
            ans ++;
        }
    }
    cout << ans << endl;
    return 0;
}