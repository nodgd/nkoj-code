#include <iostream>

using namespace std;

const int MAX_N = 50 + 5;

int n;
int a[MAX_N][MAX_N];
int x, y;
int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

int main() {
    cin >> n;
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= n; j ++) {
            cin >> a[i][j];
        }
    }
    cin >> x >> y;
    if (a[x][y]) {
        cout << "dead" << endl;
    } else {
        int ans = 0; 
        for (int i = 0; i < 8; i ++) {
            ans += a[x + dx[i]][y + dy[i]];
        }
        cout << ans << endl;
    }
    return 0;
}