#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    int N = 1000000;
    int D = 2000;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = rand() % (i - 1) + 1;
        int d = rand() % D + 1;
        printf("%d %d\n", j, d);
    }
    return 0;
}