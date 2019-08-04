#include <iostream>

using namespace std;

const int MAX_N = 100000 + 5;

int n, m;
int s[MAX_N];

int main() {
    cin >> n >> m;
    s[0] = 0;
    for (int i = 1; i <= n; i ++) {
        int a;
        cin >> a;
        s[i] = s[i - 1] + a;
    }
    for (int i = 1; i <= m; i ++) {
        int x, y;
        cin >> x >> y;
        cout << s[y] - s[x - 1] << endl;
    }
    return 0;
}