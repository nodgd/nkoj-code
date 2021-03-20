#include <bits/stdc++.h>

using namespace std;

int main() {
    string a, b;
    cin >> a;
    b = a;
    for (char &c: b) c = b[0];
    if (b < a) {
        for (char &c: b) c ++;
    }
    cout << b << endl;
}