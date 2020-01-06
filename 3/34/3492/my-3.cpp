#include <iostream>
using namespace std;
int main() {
    int n, k;
    cin >> n;
    cout << 32 - __builtin_clz(n);
}


