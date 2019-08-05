#include <iostream>

using namespace std;

const int MAX_N = 500 + 5;

int n, m;
int a[MAX_N][MAX_N];
int u[MAX_N][MAX_N];
int d[MAX_N][MAX_N];
int l[MAX_N][MAX_N];
int r[MAX_N][MAX_N];

int main() {
    cin >> n >> m;
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            cin >> a[i][j];
            l[i][j] = a[i][j] == 2 ? 0 : l[i][j - 1] + a[i][j];
            u[i][j] = a[i][j] == 2 ? 0 : u[i - 1][j] + a[i][j];
        }
    }
    int ans = 0, t;
    for (int i = n; i >= 1; i --) {
        for (int j = m; j >= 1; j --) {
            r[i][j] = a[i][j] == 2 ? 0 : r[i][j + 1] + a[i][j];
            d[i][j] = a[i][j] == 2 ? 0 : d[i + 1][j] + a[i][j];
            t = l[i][j] + r[i][j] + u[i][j] + d[i][j];
            ans = a[i][j] == 0 && ans < t ? t : ans;
        }
    }
    cout << ans << endl;
    return 0;
}