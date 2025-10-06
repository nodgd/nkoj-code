#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N, M, a[MAX_N], b[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &b[i]);
    }
    for (int i = 1, j = 1; i <= N || j <= M; ) {
        if (i > N) {
            printf("%d ", b[j]), j ++;
        } else if (j > M) {
            printf("%d ", a[i]), i ++;
        } else if (a[i] < b[j]) {
            printf("%d ", a[i]), i ++;
        } else if (a[i] > b[j]) {
            printf("%d ", b[j]), j ++;
        } else {
            i ++, j ++;
        }
    }
    printf("\n");
    return 0;
}