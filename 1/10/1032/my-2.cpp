#include <cstdio>
#include <algorithm>

const int MAX_N = 10000 + 5;

int N, M;
int a[MAX_N];

int main() {
    scanf("%d", &N);
    scanf("%d", &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        std::next_permutation(a + 1, a + 1 + N);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d", a[i]);
        if (i + 1 <= N) {
            printf(" ");
        }
    }
    printf("\n");
    return 0;
}