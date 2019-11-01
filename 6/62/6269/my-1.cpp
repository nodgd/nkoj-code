#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;

int N, M;
int a[MAX_N], b[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &b[i]);
    }
    sort(a + 1, a + 1 + N);
    sort(b + 1, b + 1 + M);
    bool ok = true;
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; j <= M && b[j] < a[i] * a[i]; j ++);
        if (j > M) {
            ok = false;
        } else {
            j ++;
        }
    }
    if (ok) {
        printf("Possible\n");
    } else {
        printf("Deja vu\n");
    }
    return 0;
}