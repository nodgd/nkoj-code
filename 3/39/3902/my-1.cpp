#include <bits/stdc++.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    n = n * (n - 1) / 2;
    n = n & 1 ? -1 : n >> 1;
    cout << n << endl;
    return 0;
}