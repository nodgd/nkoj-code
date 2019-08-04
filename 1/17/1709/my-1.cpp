#include <iostream>

using namespace std;

const int MAX_N = 10 + 5;

int n;
int a[MAX_N][MAX_N];

int main() {
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            cin >> a[i][j];
        }
    }
    for (int i = 1; i <= n; i ++) {
        int k = 1;
        for (int j = 1; j <= n; j ++) {
            if (a[i][j] < a[i][k]) {
                k = j;
            }
        }
        bool flag = true;
        for (int j = 1; j <= n; j ++) {
            if (k != j && a[i][k] >= a[i][j]) {
                flag = false;
                break;
            }
            if (i != j && a[i][k] <= a[j][k]) {
                flag = false;
                break;
            }
        }
        if (flag) {
            cout << i << " " << k << " " << a[i][k] << endl;
            break;
        }
    }
    return 0;
}