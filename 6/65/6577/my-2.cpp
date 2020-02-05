#include <bits/stdc++.h>

using namespace std;

int main() {
    long long n;
    cin >> n;
    for (int k = 3; ; k ++) {
        int m = (k - 1) * (k - 2) / 2;
        if (m > 60 || 1ll << m > n) {
            cout << k;
            break;
        }
    }
    return 0;
}