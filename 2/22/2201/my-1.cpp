#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, f[MAX_N];
char a[MAX_N];

int main() {
    for (int T = 1; scanf("%d", &N) && N; T ++) {
        if (T > 1) {
            printf("\n");
        }
        printf("Test case #%d\n", T);
        scanf("%s", a + 1);
        f[1] = 0;
        for (int i = 2, j = 0; i <= N;i ++) {
            for (; j && a[i] != a[j + 1]; j = f[j]);
            j += a[i] == a[j + 1];
            f[i] = j;
            if (j && i % (i - j) == 0) {
                printf("%d %d\n", i, i / (i - j));
            }
        }
        // printf("\n");
    }
    return 0;
}