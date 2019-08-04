#include <iostream>

using namespace std;

int get_2nd(int a, int b, int c) {
    if ((long long)(a - b) * (a - c) <= 0) {
        return a;
    }
    if ((long long)(b - a) * (b - c) <= 0) {
        return b;
    }
    return c;
}

int main() {
    int n, a, b, c;
    cin >> n;
    while (n --) {
        cin >> a >> b >> c;
        cout << get_2nd(a, b, c) << endl;
    }
    return 0;
}