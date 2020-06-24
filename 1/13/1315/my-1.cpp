#include <bits/stdc++.h>

using namespace std;

const int MAX_M = 1 << 8 | 5;
const int MAX_N = 500 << 10 | 5;

int N, M;
char b[MAX_M], a[MAX_N];
int bf[MAX_M], af[MAX_N];

int main() {
    scanf("%s%s", b + 1, a + 1);
    M = strlen(b + 1);
    bf[1] = 0;
    for (int i = 2, j = 0; i <= M; i ++) {
        for (; j && b[i] != b[j + 1]; j = bf[j]);
        j += b[i] == b[j + 1];
        bf[i] = j;  
    }
    N = strlen(a + 1);
    int k = 0;
    for (int i = 1, j = 0; i <= N; i ++, k ++) {
        for (; j && a[i] != b[j + 1]; j = bf[j]);
        j += a[i] == b[j + 1];
        af[k] = j;
        j = j < M ? j : af[k -= M];
    }
    printf("%d\n", (N - k) / M);
    return 0;
}