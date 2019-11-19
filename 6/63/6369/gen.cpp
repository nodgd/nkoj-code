#include <bits/stdc++.h>

using namespace std;

int check(int x) {
    int res = 0;
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) {
            res ++;
            do {
                x /= i;
            } while (x % i == 0);
        }
    }
    return res;
}

int main() {
    srand(time(0));
    int N = 1000;
    int Q = 1000;
    int A = 1000;
    printf("%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        int a, f = rand() & 1;
        // do {
            // a = (rand() << 15 ^ rand()) % (A * 2 / 3) + 1;
            a = (rand() << 15 ^ rand()) % A + 1;
        // } while (f && check(a) > 1 || !f && check(a) < 4);
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int k = (rand() << 15 ^ rand()) % N + 1;
        int p = (rand() << 15 ^ rand()) % A + 1;
        // if (rand() % 3 == 1) {
        //     p = rand () % 30 + 1;
        // }
        printf("%d %d\n", k, p);
    }
    return 0;
}