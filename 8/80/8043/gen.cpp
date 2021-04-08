#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data4.in", "w", stdout);

    int Q = 10000;
    long long M = 1e9;
    // static int n_[10000 + 5];
    // for (int i = 1; i <= 3e7; i ++) {
    //     int j = (rand() << 15 | rand()) % Q + 1;
    //     if (rand() % 4) j = Q / j;
    //     n_[Q - j + 1] ++;
    // }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        // int n = n_[i];
        int n = (rand() << 15 | rand()) % M + 1;
        int a = (rand() << 15 | rand()) % (M + 1);
        int b = (rand() << 15 | rand()) % (M + 1);
        printf("%d %d %d\n", n, a, b);
    }
    return 0;
}