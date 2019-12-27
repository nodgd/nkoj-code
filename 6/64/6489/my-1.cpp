#include <bits/stdc++.h>

using namespace std;

int decom(long long x) {
    int cnt = 0;
    for (long long i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            for (cnt ++; x % i == 0; x /= i);
        }
    }
    return cnt + (x > 1);
}

int main() {
    long long y, k;
    cin >> y >> k;
    for (; y % 60 != 2019 % 60; y ++);
    for (; k; y += 60) {
        if (decom(y) < 3) {
            cout << y << endl;
            k --;
        }
    }
    return 0;
}