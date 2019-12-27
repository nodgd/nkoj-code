#include <iostream>

using namespace std;

int main() {
    int n, d, sum_d, t;
    cin >> n;
    sum_d = 0;
    for (int i = 1; i <= n; i ++) {
        cin >> d;
        sum_d += d;
    }
    cin >> t;
    if (sum_d <= t) {
        cout << "OK" << endl;
    } else {
        cout << "GG" << endl;
    }
    return 0;
}