#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, a[MAX_N], b[MAX_N];
int B, na, nb, ans1, ans2;
long long A;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        A += a[i];
    }
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &b[i]);
        B = B < b[i] ? b[i] : B;
    }
    for (int i = 1; i <= N; i ++) {
        na += 1ll * a[i] * N < A;
    }
    for (int i = 1; i <= N; i ++) {
        nb += b[i] * 2 < B;
    }
    ans1 = min(na, nb);
    ans2 = max(0, na + nb - N);
    printf("%d %d\n", ans1, ans2);
    return 0;
}