#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x6747);
const int MAX_N = 500 + 5;

int N, M, X;
int p[MAX_N];

void gen_sample_1() {
    N = 20;
    M = 30;
    X = 1000;
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    FILE *f = fopen("1.in", "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % (X << 1 | 1) - X;
        fprintf(f, "%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        } while (x == y);
        if (x > y) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    fclose(f);
}
void gen_sample_2() {
    N = 500;
    M = N - 1;
    for (int i = 2; i <= N; i ++) {
        p[i] = i - 1 - Rand() % 20;
        p[i] = max(p[i], 1);
    }
    FILE *f = fopen("2.in", "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        int x = Rand() % (X << 1 | 1) - X;
        fprintf(f, "%d%c", x, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        fprintf(f, "%d %d\n", p[i], i);
    }
}

int main() {
    gen_sample_1();
    gen_sample_2();
    return 0;
}