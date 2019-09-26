#include <iostream>

using namespace std;

int main() {
    int n, m;
    cin >> n;
    m = n / 2 + 1;
    cout << m << endl;
    for (int i = 1; i <= m; i ++) {
        cout << i << " " << 1 << endl;
    }
    for (int i = m + 1; i <= n; i ++) {
        cout << m << " " << i - m + 1 << endl;
    }
    return 0;
}