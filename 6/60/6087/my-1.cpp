#include <iostream>

using namespace std;

int main() {
    int a, b, c;
    cin >> a >> b >> c;
    if (a - b * 3 - c * 3 > 0) {
        cout << "+" << endl;
    } else if (a - b * 3 + c < 0) {
        cout << "-" << endl;
    } else if (c == 0 && a - b * 3 == 0) {
        cout << "0" << endl;
    } else {
        cout << "?" << endl;
    }
    return 0;
}