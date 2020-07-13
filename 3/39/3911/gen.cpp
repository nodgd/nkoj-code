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
void dfs2(int i) {
    if (!i) return;
    dfs2(son[i][0]);
    printf("%d ", a[i]);
    dfs2(son[i][1]);
}

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    freopen("data/data5.in", "w", stdout);
    int N = 200000;
    for (int i = 1; i <= N; i ++) {
        int j = (rand() << 15 | rand()) % i + 1;
        a[i] = a[j];
        a[j] = i;
    }
    for (int i = 2; i <= N; i ++) {
        int j;
        do {
            j = i >> 1; 
            if (i > N * 0.25) j = i - 1;
            if (i > N * 0.50) j = i - 1 - rand() % 5;
            if (i > N * 0.75) j = (rand() << 15 | rand()) % (i - 1) + 1;
        } while (son[j][0] && son[j][1]);
        (son[j][0] ? son[j][1] : son[j][0]) = i;
    }
    printf("%d\n", N);
    dfs1(1);
    printf("\n");
    dfs2(1);
    printf("\n");
    return 0;
}