#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(time(0));

int main() {
    int N = 1000;
    int X = 1e6;
    set<pair<int,int>> s;

    freopen("datax.in", "w", stdout);
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x, y;
        do {
            x = Rand() % (X << 1 | 1) - X;
            y = Rand() % (X << 1 | 1) - X;
        } while (x == 0 && y == 0 || s.count(make_pair(x, y)));
        printf("%d %d\n", x, y);
        s.insert(make_pair(x, y));
    }
    return 0;
}