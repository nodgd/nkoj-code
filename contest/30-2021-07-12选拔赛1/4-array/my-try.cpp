#include <bits/stdc++.h>

using namespace std;

const int MAX_A = 1000000 + 5;

int N, A, G;
vector<int> b[MAX_A];
int f[MAX_A], g[MAX_A];

void init() {
    A = 1000000;
    G = 0;
    for (int i = 1; i <= A; i ++) {
        if (!f[i]) f[i] = 1;
        G = max(G, g[i]);
        if (g[i] == G) printf("i=%d, g=%d, f=%d\n", i, g[i], f[i]);
        for (int j = i + i; j <= A; j += i) {
            if ((i & j) == i) {
                g[j] = max(g[j], g[i] + 1);
                f[j] += f[i];
            }
        }
    }
    printf("%d\n", G);
}

int main() {
    init();

    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}