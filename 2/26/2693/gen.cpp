#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 20000 + 5;

int N, L;
int fath[MAX_N], dis[MAX_N];

int main() {
    srand(time(0));
    freopen("7.in", "w", stdout);
    int SN = 20000, N = 10;
    while (true) {
        N = SN, N = min(N, SN);
        SN -= N;
        int W = 1000;
        int L = W + rand() % (W / 2);
        printf("%d %d\n", N, L);
        for (int i = 2; i <= N; i ++) {
            fath[i] = (i + 1) / 3;

            dis[i] = rand() % (W / 2) + W / 4;
            printf("%d %d %d\n", fath[i], i, dis[i]);
        }
        if (SN > 10) printf("\n");
        else break;
    }
    return 0;
}