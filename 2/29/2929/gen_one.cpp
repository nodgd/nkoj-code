#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

const int MAX_P = 2000 + 5;
int is_prime[MAX_P];

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }

    int P = 1000;
    int Q = 2;
    int D = 2;
    printf("1 %d\n", D);
    for (int i = 1; i <= D; i ++) {
        int p, q;
        do {
            p = Rand() % P + 1;
            q = Rand() % Q + 1;
        } while ()
    }



}