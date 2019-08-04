#include <iostream>
#include <cstdlib>

using namespace std;

const int MAX_N = 100 + 5;

int n, m;
int a[MAX_N][MAX_N];

int main() {
    cin >> n >> m;
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            cin >> a[i][j];
        }
    }
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            int d = 999999999;
            for (int ii = 1; ii <= n; ii ++) {
                for (int jj = 1; jj <= m; jj ++) {
                    if (a[ii][jj]) {
                        int t = abs(i - ii) + abs(j - jj);
                        if (d > t) {
                            d = t;
                        }
                    }
                }
            }
            cout << d << " ";
        }
        cout << endl;
    }
    return 0;
}