#include <cstdio>

typedef unsigned int uint;

const int MAX_N = 30 + 5;

int N;
uint a[MAX_N];
uint f[MAX_N][MAX_N];
int fPath[MAX_N][MAX_N];
int preorder[MAX_N];

void preorderTraversal(int l, int r, int * p) {
    p[0] = fPath[l][r];
    if (l < p[0]) {
        preorderTraversal(l, p[0] - 1, p + 1);
    }
    if (p[0] < r) {
        preorderTraversal(p[0] + 1, r, p + 1 + p[0] - l);
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%u", &a[i]);
    }
    for (int i = 1; i <= N + 1; i ++) {
        f[i][i - 1] = 1;
    }
    for (int i = 1; i <= N; i ++) {
        f[i][i] = a[i];
        fPath[i][i] = i;
    }
    for (int i = N; i >= 1; i --) {
        for (int j = i + 1; j <= N; j ++) {
            for (int k = i; k <= j; k ++) {
                int tmp = f[i][k - 1] * f[k + 1][j] + a[k];
                if (f[i][j] < tmp) {
                    f[i][j] = tmp;
                    fPath[i][j] = k;
                }
            }
        }
    }
    preorderTraversal(1, N, preorder + 1);
    printf("%u\n", f[1][N]);
    for (int i = 1; i <= N; i ++) {
        printf("%d", preorder[i]);
        if (i + 1 <= N) {
            printf(" ");
        }
    }
    printf("\n");
    return 0;
}