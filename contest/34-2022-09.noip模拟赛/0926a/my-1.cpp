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
        int t = abs(a[i1] - a[i2]);
        vector<int> d;
        for (int i = 1; i * i <= t; i ++) {
            if (t % i == 0) {
                d.push_back(i);
                if (i * i < t) d.push_back(t / i);
            }
        }
        for (int i = 0; i < (int)d.size() && ans == 2; i ++) {
            int x = d[i], bx = a[i1] % x, y = 0, aa = 0;
            if (x == 1) continue;
            if (vis.count(make_pair(x, bx))) {
                continue;
            }
            vis.insert(make_pair(x, bx));
            for (int i = 1; i <= N && y != 1; i ++) {
                if (a[i] % x != bx) {
                    if (!aa) aa = a[i];
                    else y = gcd(y, a[i] - aa);
                }
            }
            if (y > 1 && aa % y == bx ||
                y == 0 && aa == 0 || 
                y == 0 && aa == bx || 
                y == 0 && aa > bx << 1) {
                printf("x=%d, bx=%d, y=%d aa=%d\n", x, bx, y, aa);
                ans = 1;
            }
        }
    }
    printf("%d\n", ans);
    return 0;
}