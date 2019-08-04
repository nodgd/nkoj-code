#include <iostream>

using namespace std;

const int MAX_N = 50 + 5;

int m, w, n;
int a[MAX_N][MAX_N];
int b[MAX_N][MAX_N];
int c[MAX_N][MAX_N];

int main() {
    cin >> m >> w >> n;
    for (int i = 1; i <= m; i ++) {
        for (int j = 1; j <= w; j ++) {
            cin >> a[i][j];
        }
    }
    for (int j = 1; j <= w; j ++) {
        for (int k = 1; k <= n; k ++) {
            cin >> b[j][k];
        }
    }
    for (int i = 1; i <= m; i ++) {
        for (int j = 1; j <= w; j ++) {
            for (int k = 1; k <= n; k ++) {
                c[i][k] += a[i][j] * b[j][k];
            }
        }
    }
    for (int i = 1; i <= m; i ++) {
        for (int k = 1; k <= n; k ++) {
            cout << c[i][k] << " ";
        }
        cout << endl;
    }
    return 0;
}