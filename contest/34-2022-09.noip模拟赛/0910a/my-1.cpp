#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N;
int a[MAX_N];
long long ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    if (N == 2) {
        printf("2\n");
        return 0;
    }
    ans = 0;
    if (N > 2 && a[1] == N - 1 && a[N] == N) {
        ans --;
    }
    for (int i = 1; i < N; i ++) {
        if (a[i] == N || a[i + 1] == N) break;
        if (a[i] > a[i + 1]) {
            ans ++;
            swap(a[i], a[i + 1]);
        }
    }
    ans += 1ll * N * (N - 1);
    printf("%lld\n", ans);
    return 0;
}