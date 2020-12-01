#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N;
int id[MAX_N];

int main() {
    srand(time(0));
    N = 100000;
    string fn = "datax.in";
    FILE *f = fopen(fn.c_str(), "wb");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        id[i] = id[j], id[j] = i;
    }
    for (int i = 2; i <= N; i ++) {
        // int j = 1;
        // if (i >= N * 0.05) j = i - 1 - rand() % 20;
        // if (i >= N * 0.3) j = i >> 1;
        // if (i >= N * 0.35) j = N * 0.15 + (rand() << 15 | rand()) % (int)(N * 0.15) + 1;
        // if (i >= N * 0.85) j = (rand() << 15 | rand()) % (i - 1) + 1;
        int j = (rand() << 15 | rand()) % (i - 1) + 1;
        j = max(1, min(i - 1, j));
        fprintf(f, "%d %d\n", id[i], id[j]);
    }
    fclose(f);
    return 0;
}