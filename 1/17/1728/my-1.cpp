#include <iostream>

using namespace std;

const int MAX_N = 50 + 5;

int n;
long long a[MAX_N];

int main() {
    cin >> n;
    for (int i = 0; i < n; i ++) {
        a[i] = 1;
        for (int j = i - 1; j >= 1; j --) {
            a[j] += a[j - 1];
        }
        for (int j = 0; j <= i; j ++) {
            cout << a[j] << " ";
        }
        cout << endl;
    }
    return 0;
}