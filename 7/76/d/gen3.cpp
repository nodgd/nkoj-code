#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data5-13.in", "w", stdout);
    int S = 200000;
    vector<int> nv;
    for (int n; S >= 10; S -= n) {
        // n = 4;
        n = 4 + rand() % 7;
        nv.push_back(n);
    }

    printf("%d\n", (int)nv.size());
    for (int x: nv) {
        printf("%d\n", x);
    }
    return 0;
}