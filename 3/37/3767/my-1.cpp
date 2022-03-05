#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, a[MAX_N], b[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = N; i >= 1; i --) {
        for (int &j = b[i] = i + 1; j <= N && a[i] >= a[j]; j = b[j]);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d\n", b[i] <= N ? b[i] : 0);
    }
    return 0;
}