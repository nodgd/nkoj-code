#include <bits/stdc++.h>

using namespace std;

int A, B, M;
int a[1005], b[1005];
int e[1005][1005];

int main(int argc, char* argv[]) {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int T = atoi(argv[1]);
    assert(1 <= T && T <= 10);
    char fn[100];
    sprintf(fn, "data/data%d.in", T);
    FILE *f = fopen(fn, "w");
    A = T <= 2 ? 16 :
        T <= 4 ? 100 :
        1000;
    B = A;
    if (A > 100) {
        if (rand() % 2) A -= rand() % (A / 100);
        else B -= rand() % (B / 100);
    }
    M = T <= 2 ? 20 :
        T <= 4 ? 2000 :
        100000;
    int D = (2 * M - 1) / min(A, B) + 1;
    if (T == 1 || T == 3) D += 1;
    if (T >= 5) D += 10 - T;
    fprintf(f, "%d %d %d\n", A, B, M);
    for (int i = 1; i <= M; i ++) {
        int u, v;
        do {
            u = rand() % A + 1;
            v = rand() % B + 1;
        } while (a[u] >= D || b[v] >= D || e[u][v]);
        fprintf(f, "%d %d\n", u, v);
        a[u] ++, b[v] ++;
        e[u][v] ++;
    }
    while (clock() < 1000);
    return 0;
}