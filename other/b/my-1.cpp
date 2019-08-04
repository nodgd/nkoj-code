#include <iostream>

using namespace std;

long long A, a[10];
void add(long long x) {
    a[++ A] = x;
}
void div(long long x) {
    for (int i = 1; i <= A; i ++) {
        if (a[i] % x == 0) {
            a[i] /= x;
            return;
        }
    }
}
long long mul() {
    long long ans = 1, p = 1000000007;
    for (int i = 1; i <= A; i ++) {
        ans = a[i] % p * ans % p;
    }
    return ans;
}

int main() {
    long long n, m;
    cin >> n >> m;
    if (m == 1) {
        add(n); add(n + 1);
        div(2);
    } else if (m == 2) {
        add(n); add(n + 1); add(2 * n + 1);
        div(2); div(3);
    } else if (m == 3) {
        add(n); add(n); add(n + 1); add(n + 1);
        div(2); div(2);
    } else {
        add(n); add(n + 1); add(2 * n + 1); add(3 * n * n + 3 * n - 1);
        div(2); div(3); div(5);
    }
    cout << mul() << endl;
    return 0;
}