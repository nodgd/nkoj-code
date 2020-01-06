#include <iostream>
using namespace std;
int main() {
    int n, k;
    cin >> n;
    for (k = 1; 1 << k <= n; k ++);
    cout << k;
}


