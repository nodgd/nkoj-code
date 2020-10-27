#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    freopen("data/data10.in", "w", stdout);
    int T = 100000;
    int N = 10000000;
    set<pair<int,int>> s;
    printf("%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int n, m;
        do {
            n = (rand() << 15 | rand()) % N + 1;
            m = (rand() << 15 | rand()) % N + 1;
            if (n < m) swap(n, m);
        } while (s.count(make_pair(n, m)));
        printf("%d %d\n", n, m);
        s.insert(make_pair(n, m));
    }
    return 0;
}