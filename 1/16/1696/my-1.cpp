#include <iostream>

using namespace std;

const int MAX_N = 1000 + 5;

int n, m;
int light[MAX_N];

int main() {
    int n;
    cin >> n >> m;
    for (int i = 1; i <= m; i ++) {
        for (int j = i; j <= n; j += i) {
            light[j] = 1 - light[j];
        }
    }
    for (int i = 1; i <= n; i ++) {
        if (!light[i]) {
            cout << i << " ";
        }
    }
    cout << endl;
    return 0;
}