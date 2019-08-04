#include <iostream>

using namespace std;

const int MAX_N = 20 + 5;

int n;
int a[MAX_N][MAX_N];

int main() {
    cin >> n;
    int x = 1;
    for (int i = 1; i <= n / 2; i ++) {
        int j = n + 1 - i;
        for (int k = i; k < j; k ++) a[k][j] = x ++;
        for (int k = j; k > i; k --) a[j][k] = x ++;
        for (int k = j; k > i; k --) a[k][i] = x ++;
        for (int k = i; k < j; k ++) a[i][k] = x ++;
    }
    if (n % 2) a[n / 2 + 1][n / 2 + 1] = x ++;
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            cout << a[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}