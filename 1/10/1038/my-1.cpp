#include <iostream>

using namespace std;

int main() {
    string a;
    cin >> a;
    for (int i = 0; i < a.length(); i ++) {
        if (i + 1 == a.length() || a[i] > a[i + 1]) {
            a.erase(i, 1);
            break;
        }
    }
    cout << a << endl;
    return 0;
}