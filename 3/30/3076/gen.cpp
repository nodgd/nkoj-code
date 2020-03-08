#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 200;
    int X = 10000000;
    printf("%d\n", N);
    set<pair<int, int>> s;
    for (int i = 1; i <= N; i ++) {
        int x, y;
        while (true) {
            x = (rand() << 15 | rand()) % (X + 1);
            y = (rand() << 15 | rand()) % (X + 1);
            if (y < x * 0.7 || y > x * 1.3) {
                continue;
            }
            if (s.count(make_pair(x, y)) == 0) {
                break;
            }
        }
        s.insert(make_pair(x, y));
        printf("%d %d\n", x, y);
    }
    return 0;
}