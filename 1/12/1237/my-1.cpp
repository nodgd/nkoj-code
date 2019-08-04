#include <iostream>

using namespace std;

int main() {
    int n;
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        string a;
        cin >> a;
        cout << (a[a.length() - 1] % 2 ? "odd" : "even") << endl;
    }
    return 0;
}