#include <bits/stdc++.h>

using namespace std;

int N, M, K;
char a[55][55];

int main() {
    cin >> N >> M >> K;
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= M; y ++) {
            a[x][y] = '.';
        }
    }
    for (int i = 1; i <= K; i ++) {
        int x, y;
        string c, d;
        cin >> x >> y >> c >> d;
        if (1 <= x && x <= N && 1 <= y && y <= M) {
            if (d == "R") {
                for (; y <= M; y ++) a[x][y] = c[0];
            } else if (d == "L") {
                for (; y >= 1; y --) a[x][y] = c[0];
            } else if (d == "U") {
                for (; x >= 1; x --) a[x][y] = c[0];
            } else {
                for (; x <= N; x ++) a[x][y] = c[0];
            }
        }
    }
    for (int x = 1; x <= N; x ++) {
        cout << a[x] + 1 << endl;
    }
    return 0;
}