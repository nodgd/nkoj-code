#include <iostream>

using namespace std;

int main() {
    int x, i, b[10];
    cin >> x;
    if (x == 0) {
        cout << 0;
    }
    for (i = 0; x; i ++) {
        b[i] = x % 2;
        x /= 2;
    }
    for (i --; i >= 0; i --) {
        cout << b[i];
    }
    cout << endl;
    return 0;
}