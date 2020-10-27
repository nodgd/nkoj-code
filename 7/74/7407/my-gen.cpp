#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    int N = 1000000 - rand() * 200 - rand();
    int M = 1;
    int a, b, c;
    do {
        a = rand() % 1001;
        b = rand() % 1001;
        c = rand() % 1001;
    } while ((c * a + b) % (N - 2) + 2 != 2);
    printf("%d %d %d %d %d\n", N, M, a, b, c);
    return 0;
}