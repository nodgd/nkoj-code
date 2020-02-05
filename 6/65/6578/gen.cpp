#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 5000;
    int A = 1000000000;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 30 ^ rand() << 15 ^ rand()) % (A + 1);
        int b = (rand() << 30 ^ rand() << 15 ^ rand()) % (A + 1);
        int c = (rand() << 30 ^ rand() << 15 ^ rand()) % (A + 1);
        printf("%d %d %d\n", a, b, c);
    }
    return 0;
}