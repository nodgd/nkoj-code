#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int a[MAX_N], son[MAX_N][2];

void dfs1(int i) {
    if (!i) return;
    printf("%d ", a[i]);
    dfs1(son[i][0]);
    dfs1(son[i][1]);
}
void dfs3(int i) {
    if (!i) return;
    dfs3(son[i][0]);
    dfs3(son[i][1]);
    printf("%d ", a[i]);
}

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data10.in", "w", stdout);
    int N = 1000000;
    N -= ~N & 1;
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 2, j; i <= N; i += 2) {
        do {
            j = i >> 1; 
            if (i > N * 0.25) j = i - 1;
            if (i > N * 0.50) j = i - 1 - rand() % 5;
            if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
            j = min(i - 1, max(1, j));
        } while (son[j][0] || son[j][1]);
        son[j][0] = i;
        son[j][1] = i + 1;
    }
    printf("%d\n", N);
    dfs1(1);
    printf("\n");
    dfs3(1);
    printf("\n");
    return 0;
}