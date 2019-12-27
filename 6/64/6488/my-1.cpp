#include <iostream>
#include <algorithm>

using namespace std;

int n, m, a[2000 + 5], x;

int main() {
    cin >> n;
    m = 0;
    for (int i = 1; i <= n; i ++) {
        cin >> x;
        if (x % 60 == 2019 % 60) {
            a[++ m] = x;
        }
    }
    sort(a + 1, a + 1 + m);
    for (int i = 1; i <= m; i ++) {
        cout << a[i] << " ";
    }
    cout << endl;
    return 0;
}