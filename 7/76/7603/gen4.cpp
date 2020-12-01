#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data5-17.in", "w", stdout);
    int S = 200000;
    int n = S;
    n -= (rand() << 15 | rand()) % 150000;
    printf("2\n%d\n%d\n", n, S - n);
    return 0;
}