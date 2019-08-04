#include <iostream>

using namespace std;

const int MAX_N = 10 + 5;

int a[MAX_N];

int main() {
    for (int i = 1; i <= 10; i ++) {
        cin >> a[i];
    }
    int h;
    cin >> h;
    h += 30;
    int ans = 0;
    for (int i = 1; i <= 10; i ++) {
        if (a[i] <= h) {
            ans ++;
        }
    }
    cout << ans << endl;
    return 0;
}