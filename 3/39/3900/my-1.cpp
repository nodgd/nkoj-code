#include <bits/stdc++.h>

using namespace std;

long long f[50];

int main() {
    f[0] = 1;
    for (int i = 2; i <= 50; i ++) {
        f[i] = f[i - 1] + f[i - 2];
    }
    int n;
    cin >> n;
    cout << f[n] << " " << f[n + 1] << endl;
    return 0;
}