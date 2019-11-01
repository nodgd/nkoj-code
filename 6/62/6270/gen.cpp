#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    int N = 200000;
    int D = 10000;
    printf("%d\n", N);
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N / 5) j = i - 1;
        if (i > N / 5 * 2) j = i - 1 - rand() % 10;
        if (i > N / 5 * 3) j = N / 5 * 3 - rand() % 5;
        if (i > N / 5 * 4) j = rand() % (i - 1) + 1;
        int x = rand() % (D + 1);
        x = D - rand() % 100;
        printf("%d %d\n", j, x);
    }
    return 0;
}