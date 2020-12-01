#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data5-6.in", "w", stdout);
    int S = 200000;
    int N = 200000;
    vector<int> nv;
    for (int n = 60000; n <= N; ) {
        n += (rand() << 15 | rand()) % 10000 + 1;
        n = min(n, N);
        if (S < n) break;
        S -= n;
        nv.push_back(n);
    }
    for (int n = N; n >= 4 && S >= n; n --) {
        S -= N;
        nv.push_back(n);
    }
    printf("%d\n", (int)nv.size());
    for (int x: nv) {
        printf("%d\n", x);
    }
    return 0;
}