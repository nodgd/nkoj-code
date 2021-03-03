#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data1.in", "w", stdout);
    int N = 100;
    int X = 10000;
    printf("%d\n", N);
    set<pair<int,int>> s;
    for (int i = 1; i <= N; i ++) {
        int x, y;
        do {
            x = (rand() << 30 | rand() << 15 | rand()) % (X + 1);
            y = (rand() << 30 | rand() << 15 | rand()) % (X + 1);
        } while (s.count(make_pair(x, y)));
        s.insert(make_pair(x, y));
        printf("%d %d\n", x, y);
    }
    return 0;
}