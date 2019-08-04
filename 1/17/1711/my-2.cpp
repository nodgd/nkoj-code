#include <iostream>
#include <cstdlib>

using namespace std;

const int MAX_N = 100 + 5;

int n, m;
int a[MAX_N][MAX_N];
int d[MAX_N][MAX_N];

int main() {
    cin >> n >> m;
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            cin >> a[i][j];
            d[i][j] = 999999999;
        }
    }
    for (int ii = 1; ii <= n; ii ++) {
        for (int jj = 1; jj <= m; jj ++) {
            if (a[ii][jj]) {
                for (int i = 1; i <= n; i ++) {
                    for (int j = 1; j <= m; j ++) {
                        int t = abs(i - ii) + abs(j - jj);
                        if (d[i][j] > t) {
                            d[i][j] = t;
                        }
                    }
                }
            }
        }
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            cout << d[i][j] << " ";
        }
        cout << endl;
    }
    return 0;
}