#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N, ans, a[MAX_N];
set<pair<int,int>> vis;
mt19937 Rand(12345);

inline int gcd(int x, int y) {
    for (int t; y; t = x, x = y, y = t % x);
    return x;
}
vector<int> get_divisor(int x) {
    vector<int> d;
    for (int i = 1; i * i <= x; i ++) {
        if (x % i == 0) {
            d.push_back(i);
            if (i * i < x) {
                d.push_back(x / i);
            }
        }
    }
    sort(d.begin(), d.end());
    return d;
}
bool check(int x, int b) {
    int y = 0;
    for (int i = 1; i <= N && (!y || y > 1 && y > b); i ++) {
        if (a[i] % x == b) continue;
        if (a[i] < b) return 0;
        y = gcd(y, a[i] - b);
    }
    return y > 1 && y > b;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + N);
    N = unique(a + 1, a + 1 + N) - a - 1;
    ans = N == 1 ? 1 : 2;
    for (int rd = 1; rd <= 30 && ans == 2; rd ++) {
        int i1 = Rand() % N, i2;
        do {
            i2 = Rand() % N + 1;
        } while (i1 == i2);
        vector<int> d = get_divisor(abs(a[i1] - a[i2]));
        for (int x: d) {
            if (check(x, a[i1] % x)) {
                ans = 1;
                break;
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}