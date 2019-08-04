#include <iostream>

using namespace std;

const int MAX_N = 1000 + 5;

int n;
int a[MAX_N];
int b[MAX_N];

int main() {
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> a[i];
    }
    for (int i = 1; i <= n; i ++) {
        cin >> b[i];
    }
    int ans = 0;
    for (int i = 1; i <= n; i ++) {
        ans += a[i] * b[i];
    }
    cout << ans << endl;
    return 0;
}