#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

char str[MAX_N];

int main() {
    {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
        for (int i = 1; i < 1e9; i += rand());
    }
    freopen("datax.in", "w", stdout);
    int N = 50000;
    int Q = 50000;
    int Z = 26;
    for (int i = 1; i <= N; i ++) {
        str[i] = rand() % Z + 'a';
        if (i > 1 && rand() % 3) str[i] = str[i - 1];
    }
    printf("%s %d %d\n", str + 1, Q, 0);
    for (int i = 1; i <= Q; i ++) {
        int op = rand() % 2 + 1;
        op = 2;
        if (op == 1) {
            char ch = rand() % Z + 'a';
            if (rand() % 3) ch = str[N];
            printf("%d %c\n", op, ch);
            str[++ N] = ch;
        } else {
            int l = (rand() << 15 | rand()) % N + 1;
            int r = (rand() << 15 | rand()) % N + 1;
            if (l > r) swap(l, r);
            printf("%d %d %d\n", op, l, r);
        }
    }
    return 0;
}