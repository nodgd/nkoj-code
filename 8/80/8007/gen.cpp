#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {
    srand(time(0));
    assert(argc == 2);
    int T = atoi(argv[1]);
    srand(T);
    for (int i = 1; i < 1e9; i += rand());
    char fn[100];
    sprintf(fn, "data/data%d.in", T);
    freopen(fn, "w", stdout);
    int N = T <= 2 ? 10 :
            T <= 4 ? 20 :
            T <= 8 ? 100 :
            T <= 10 ? 500 :
            500000;
    int K = 11 <= T && T <= 12 ? 1 :
            13 <= T && T <= 16 ? 100 :
            500;
    for (int i = 1; i <= N; i ++) {
        int x = rand() % 2 | i == 1;
        printf("%d", x);
    }
    printf("\n");
    printf("%d\n", K);
    int P = 1000000007;
    for (int i = 1; i <= K; i ++) {
        int a = (rand() << 15 | rand()) % P;
        a += !a && i == K;
        printf("%d%c", a, i < K ? ' ' : '\n');
    }
    return 0;
}