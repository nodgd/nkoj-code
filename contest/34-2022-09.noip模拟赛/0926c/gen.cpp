#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;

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

    int N = 4;
    int A = 5;
    printf("%d\n", N);
    set<int> sa;
    for (int i = 1, a; i <= N; i ++) {
        do {
            a = Rand() % A + 1;
        } while (sa.count(a));
        sa.insert(a);
    }
    for (int a: sa) {
        printf("%d%c", a, a == *sa.rbegin() ? '\n' : ' ');
    }
    return 0;
}