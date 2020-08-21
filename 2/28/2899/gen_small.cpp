#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

inline int rand_int() {
    int x = rand() << 15 ^ rand();
    return x << 1 | rand();
}

int main() {
    srand(time(0));
    freopen("datax.in", "w", stdout);
    int N = 5;
    int Q = 5;
    int X = (1 << 3) - 1;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = rand_int() & X;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int fa = rand_int() % (i - 1) + 1;
        printf("%d %d\n", i, fa);
    }
    printf("%d\n", Q);
    for (int i = 1; i <= Q; i ++) {
        int op = rand() % 2;
        if (op == 1) {
            int u = rand_int() % N + 1;
            int v = rand_int() % N + 1;
            printf("Q %d %d\n", u, v);
        } else {
            int u = rand_int() % N + 1;
            int v = rand_int() & X;
            printf("C %d %d\n", u, v);
        }
    }
    return 0;

}