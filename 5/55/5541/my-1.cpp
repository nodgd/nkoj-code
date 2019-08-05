#include <iostream>

using namespace std;

void run() {
    int n, a, c = 3;
    bool flag = true;
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        cin >> a;
        if (a == c) {
            flag = false;
        } else {
            c = 6 - a - c;
        }
    }
    cout << (flag ? "YES" : "NO") << endl;
}

int main() {
    int T;
    cin >> T;
    while (T --) {
        run();
    }
    return 0;
}