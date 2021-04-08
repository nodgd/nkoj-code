#include <bits/stdc++.h>

using namespace std;

bool is_prime(int x) {
    if (x < 2) return false;
    for (int i = 2; i * i <= x; i ++) {
        if (x % i == 0) return false;
    }
    return true;
}

int main(int argc, char* argv[]) {
    assert(argc == 2);
    int T = atoi(argv[1]);
    srand(T);
    for (int i = 1; i < 1e9; i += rand());
    char fn[100];
    sprintf(fn, "data/data%d.in", T);
    freopen(fn, "w", stdout);
    if (T == -3) T = 3;
    if (T == -4) T = 11;
    assert(1 <= T && T <= 13);

    int Q = 70, P;
    do {
        P = (rand() << 15 | rand());
    } while (P < 1e7 || P > 1.05e9 || !is_prime(P));
    printf("%d %d\n", Q, P);
    int N = 100000;
    if (T == 1) N = 30;
    if (T == 2 || T == 3) N = 100;
    if (T == 4) N = 1000;
    if (T == 11 || T == 12) N = 20000;

    set<int> abc;
    for (int i = 1; i <= Q; i ++) {
        int A, B, C;
        if (T == 2 || T == 11) {
            do {
                A = (rand() << 15 | rand()) % N + 1;
                if (i == Q) A = N;
                B = C = A;
            } while (abc.count(A));
            abc.insert(A);
        } else {
            do {
                A = (rand() << 15 | rand()) % N + 1;
                B = (rand() << 15 | rand()) % N + 1;
                C = (rand() << 15 | rand()) % N + 1;
            } while (i > Q * 0.3 && min(min(A, B), C) <= N * 0.5);
            if (i == Q) A = B = C = N;
            if (T == 5) A = 1;
            if (T == 6) B = 1;
            if (T == 7) C = 1;
            if (T == 8) A = rand() % 100 + 1;
            if (T == 9) B = rand() % 100 + 1;
            if (T == 10) C = rand() % 100 + 1;
        }
        printf("%d %d %d\n", A, B, C);
    }
    return 0;
}