#include <iostream>

using namespace std;

void decom(int x) {
    if (x > 1) {
        for (int i = 2; i * i <= x; i ++) {
            if (x % i == 0) {
                do {
                    x /= i;
                } while (x % i == 0);
                cout << i;
                if (x > 1) {
                    cout << " ";
                }
            }
        }
        if (x > 1) {
            cout << x;
        }
    }
    cout << endl;
}

int main() {
    int n, x;
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> x;
        decom(x);
    }
    return 0;
}