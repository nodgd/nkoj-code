#include <iostream>

using namespace std;

bool is_prime(int x) {
    if (x < 2) {
        return false;
    }
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    int m;
    cin >> m;
    for (m -= 1 - m % 2; m >= 5; m -= 2) {
        if (is_prime(m) && is_prime(m - 2)) {
            break;
        }
    }
    cout << m - 2 << " " << m << endl;
    return 0;
}