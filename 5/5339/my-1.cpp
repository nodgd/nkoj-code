#include <iostream>

using namespace std;

bool check(long long x) {
    if (x < 4 || x % 2) {
        return false;
    }
    int cnt = 0;
    while (x) {
        cnt += x % 2;
        x /= 2;
    }
    return cnt == 1 || cnt == 2;
}

int main() {
    int T;
    long long n;
    cin >> T;
    for (int i = 1; i <= T; i ++) {
        cin >> n;
        cout << (check(n) ? "YES" : "NO") << endl;
    }
    return 0;
}