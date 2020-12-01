#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int id[MAX_N];

int main() {
    N = 10000;
    M = N;
    int W = 1e4;
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        id[i] = id[j], id[j] = i;
    }
    string fn = "datax.in";
    FILE *f = fopen(fn.c_str(), "wb");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int w, k;
        k = (rand() << 15 | rand()) % N + 1;
        w = (rand() << 15 | rand()) % W + 1;
        fprintf(f, "%d %d\n", w, id[k]);
    }
    fclose(f);
    return 0;
}