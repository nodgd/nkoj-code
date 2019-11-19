#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 300000 + 5;

int son[MAX_N], bro[MAX_N], L[MAX_N], R[MAX_N];

void dfs(int i, int &l) {
    if (!son[i]) {
        L[i] = l;
        R[i] = l += 1 + rand() % 3;
    } else {
        L[i] = l;
        for (int j = son[i]; j; j = bro[j]) {
            dfs(j, l);
        }
        R[i] = l;
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    int M = 300000;
    for (int i = 1; i <= M; i ++) {
        int fa = i - rand() % 10 - 1;
        fa = fa < 0 ? 0 : fa;
        bro[i] = son[fa];
        son[fa] = i;
    }
    int N = 1;
    dfs(0, N);
    for (int i = 1; i <= M; i ++) {
        int j = rand() % i + 1;
        son[i] = son[j];
        son[j] = i;
    }
    printf("%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int j = son[i];
        int a = (rand() << 15 | rand()) % 1000000000 + 1;
        printf("%d %d %d\n", L[j], R[j], a);
    }
    return 0;
}