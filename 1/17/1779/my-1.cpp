#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000 + 5;

int N, M;
int a[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        a[i] = i;
    }
    for (int i = 1, j; i <= M; i ++) {
        scanf("%d", &j);
        swap(a[j], a[j + 1]);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", a[i]);
    }
    return 0;
}