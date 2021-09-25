#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int N;
double K;
int fath[MAX_N];
int a[MAX_N];

int main() {
    scanf("%d%lf", &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        fath[i] = i / K;
    }
    sort(a + 1, a + 1 + N, greater<int>());
    do {
        int ok = 1;
        for (int i = N; fath[i] && ok; i --) {
            ok &= a[fath[i]] <= a[i];
        }
        if (ok) break;
    } while(prev_permutation(a + 1, a + 1 + N));
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", a[i], i < N ? ' ' : '\n');
    }
    return 0;
}