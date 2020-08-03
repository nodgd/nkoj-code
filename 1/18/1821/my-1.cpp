#include <bits/stdc++.h>

using namespace std;

int K, N, p[105];
priority_queue<pair<int, int>> pq;

int main() {
    scanf("%d%d", &K, &N);
    for (int i = 1; i <= K; i ++) {
        scanf("%d", &p[i]);
    }
    pq.push(make_pair(-1, 1));
    while (N --) {
        int i = pq.top().second;
        long long x = pq.top().first, y;
        pq.pop();
        if (- (y = x * p[i]) <= INT_MAX) {
            pq.push(make_pair(y, i));
        }
        if (i < K && x % p[i] == 0 && -(y = x / p[i] * p[i + 1]) <= INT_MAX) {
            pq.push(make_pair(y, i + 1));
        }
    }
    printf("%d\n", -pq.top().first);
    return 0;
}