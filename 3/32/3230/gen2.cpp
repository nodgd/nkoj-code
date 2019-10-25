#include <bits/stdc++.h>

using namespace std;

int main() {
    freopen("datax.in", "w", stdout);
    srand(time(0));
    
    int N = 2;
    int Q = 2;
    int M = 5;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % M + 1;
        int b = (rand() << 15 | rand()) % M + 1;
        printf("%d %d\n", a, b);
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int m = (rand() << 15 | rand()) % (M + 1);
        printf("%d%c", m, i < Q ? ' ' : '\n');
    }
    return 0;
}