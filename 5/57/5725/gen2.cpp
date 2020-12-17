#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, Q, S;
int r[MAX_N];
int t[MAX_N];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());

    static char fn[100];
    sprintf(fn, "sandglass1.in");
    FILE *f = fopen(fn, "wb");

    N = 1000;
    Q = 1000;
    int S = 1e9;

    int X = 9396;
    for (int i = 1; i <= N; i ++) {
        r[i] = r[i - 1] + 6000 * (1 + rand() % 2);
    }
    sort(r + 1, r + 1 + N);
    for (int i = 1; i <= Q; i ++) {
        t[i] = r[i] + rand() % (r[i + 1] - r[i] - 1000);
    }
    sort(t + 1, t + 1 + Q);

    fprintf(f, "%d\n%d\n", X, N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", r[i], i < N ? ' ' : '\n');
    }
    fprintf(f, "%d\n", Q);
    int a0 = (rand() << 15 | rand()) % (X + 1);
    for (int i = 1; i <= Q; i ++) {
        int a = (rand() << 15 | rand()) % (X + 1);
        a = a0;
        fprintf(f, "%d %d\n", t[i], a);
    }
    fclose(f);
    return 0;
}