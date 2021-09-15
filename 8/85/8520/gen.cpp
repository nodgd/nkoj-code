#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 20 | 5;

int N, Q;
int a[MAX_N];

int main() {
    srand(time(0));
    for (int P = 0; P <= 19; P ++) {
        N = 1 << P;
        Q = pow(10, (int)ceil(log10(N)));
        Q = min(Q, (int)5e5);
        if (!P) N = 4, Q = 4;

        static char fn[100];
        sprintf(fn, "data/%d.in", P);
        freopen(fn, "w", stdout);

        printf("%d\n", N);
        for (int i = 1; i <= N; i ++) {
            int j = (rand() << 15 | rand()) % 19260817 % i + 1;
            a[i] = a[j], a[j] = i;
        }
        for (int i = 1; i <= N; i ++) {
            printf("%d%c", a[i], i < N ? ' ' : '\n');
        }
        printf("%d\n", Q);
        for (int i = 1; i <= Q; i ++) {
            int op = rand() % 2, x, y;
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % N + 1;
            } while (op == 1 && x == y);
            printf("%d %d %d\n", op, x, y);
        }
        fclose(stdout);
    }
    return 0;
}