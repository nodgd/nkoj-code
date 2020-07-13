#include <bits/stdc++.h>

using namespace std;

int main() {
    string a, b;
    int x = 1, y = 1;
    cin >> a >> b;
    for (char c: a) {
        x = x * (c - 'A' + 1) % 47;
    }
    for (char c: b) {
        y = y * (c - 'A' + 1) % 47;
    }
    if (x == y) {
        cout << "GO" << endl;
    } else {
        cout << "STAY" << endl;
    }
    return 0;
}