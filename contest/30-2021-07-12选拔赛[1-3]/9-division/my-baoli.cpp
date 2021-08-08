#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

int N, K;
pair<int,int> d[MAX_N];

int main() {
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        d[i] = make_pair(N % i, i);
    }
    sort(d + 1, d + 1 + N);
    for (int i = 1; i <= N; i ++) {
        printf("%d mod %d = %d\n", N, d[i].second, d[i].first);
    }
    printf("%d mod %d = %d\n", N, d[K].second, d[K].first);
    return 0;
}