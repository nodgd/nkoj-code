#include <iostream>

using namespace std;

const int MAX_N = 100 + 5;

int n;
int a[MAX_N][MAX_N];

int main() {
    cin >> n;
    int x = 1;
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= i; j ++) {
            a[i + 1 - j][j] = x ++;
        }
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n + 1 - i; j ++) {
            cout << a[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}