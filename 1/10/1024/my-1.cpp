#include <cstdio>
#include <functional>
#include <algorithm>

const int MAX_N = 100000 + 5;
const int MAX_M = 100000 + 5;

int N, M;
int aw[MAX_N];
int cw[MAX_M], cp[MAX_M];
long long cs[MAX_M];

bool cmpChildren(int i, int j) {
    return cw[i] > cw[j];
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &aw[i]);
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &cw[i]);
    }
    for (int i = 1; i <= M; i ++) {
        cp[i] = i;
    }
    std::sort(aw + 1, aw + 1 + N, std::greater<int>());
    std::sort(cp + 1, cp + 1 + M, cmpChildren);
    for (int i = 1, j = 1; i <= N; i ++) {
        int jj = cp[j];
        cs[jj] += aw[i];
        j ++;
        if (j > M) {
            j = 1;
        }
    }
    for (int i = 1; i <= M; i ++) {
        printf("%d", cs[i]);
        if (i < M) {
            printf(" ");
        }
    }
    printf("\n");
    return 0;
}