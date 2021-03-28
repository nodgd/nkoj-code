#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {
    assert(argc == 2);
    int T = atoi(argv[1]);
    srand(T);
    for (int i = 1; i <= 1e9; i += rand());
    char fn[100];
    sprintf(fn, "data/data%d.in", T);
    freopen(fn, "w", stdout);

    int N = T <= 2 ? 5000 :
            T <= 4 ? 10000 : 
            14 <= T && T <= 16 ? 70000 :
            100000;
    int Q = N;
    (T & 1 ? N : Q) -= rand() % 100;
    int X = (1 << 24) - 1;
    int Y = (rand() << 15 | rand()) % (X / 4) + X / 2;
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() << 15 | rand()) % X + 1;
        int b = (rand() << 15 | rand()) % X + 1;
        if (5 <= T && T <= 7) b = (rand() << 15 | rand()) % (X - Y + 1) + Y;
        if (8 <= T && T <= 11) b = (rand() << 15 | rand()) % Y + 1;
        printf("%d %d\n", a, b);
    }
    for (int i = 1; i <= Q; i ++) {
        int l = (rand() << 15 | rand()) % N + 1;
        int r = (rand() << 15 | rand()) % N + 1;
        if (l > r) swap(l, r);
        if (12 <= T && T <= 13) l = 1, r = N;
        int c = (rand() << 15 | rand()) % X + 1;
        int d = (rand() << 15 | rand()) % X + 1;
        if (5 <= T && T <= 7) d = (rand() << 15 | rand()) % Y + 1;
        if (8 <= T && T <= 11) d = (rand() << 15 | rand()) % (X - Y + 1) + Y;
        printf("%d %d %d %d\n", l, r, c, d);
    }
    return 0;
}