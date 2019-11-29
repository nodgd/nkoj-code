#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_2M = 1 << 16 | 5;

int N, M;
int c[MAX_2M];

int main() {
    scanf("%d%d\n", &N, &M);
    for (int i = 1; i <= N; i ++) {
        int res = 0, S, T = 0;
        scanf("%d", &S);
        c[S] ++;
        do {
            res += c[T];
        } while (T = T - 1 & S);
        printf("%d\n", res);
    }
    return 0;
}