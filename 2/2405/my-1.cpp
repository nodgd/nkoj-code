#include <iostream>

using namespace std;

void decom(int x) {
    int i;
    for (i = 1; i * i <= x; i ++) {
        if (x % i == 0) {
            cout << i;
            if (i != x) {
                cout << " ";
            }
        }
    }
    while (i * i >= x) {
        i --;
    }
    for (; i >= 1; i --) {
        if (x % i == 0) {
            cout << x / i;
            if (i != 1) {
                cout << " ";
            }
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