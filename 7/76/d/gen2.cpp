#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data4-4.in", "w", stdout);
    int S = 200000;
    int N = 1000;
    vector<int> nv;
    for (int n; S >= N; S -= n) {
        n = N - rand() % 100;
        nv.push_back(n);
    }

    printf("%d\n", (int)nv.size());
    for (int x: nv) {
        printf("%d\n", x);
    }
    return 0;
}