#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 1e9;
    int M = N;
    int n = (rand() << 15 | rand()) % N + 1;
    for (int i = 1; i < 1e9; i += rand());
    int m = (rand() << 15 | rand()) % M + 1;
    printf("%d %d\n", n, m);
    return 0;
}