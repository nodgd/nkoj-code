#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 1000 + 5;

int A, B, C, K;
i64 a[MAX_N], b[MAX_N], c[MAX_N];

int main() {
    scanf("%d%d%d%d", &A, &B, &C, &K);
    for (int i = 1; i <= A; i ++) {
        scanf("%lld", &a[i]);
    }
    for (int i = 1; i <= B; i ++) {
        scanf("%lld", &b[i]);
    }
    for (int i = 1; i <= C; i ++) {
        scanf("%lld", &c[i]);
    }
    sort(a + 1, a + 1 + A, greater<i64>());
    sort(b + 1, b + 1 + B, greater<i64>());
    sort(c + 1, c + 1 + B, greater<i64>());
    auto cmp = [&] (int i, int j) {
        i64 x = a[i >> 20] + b[i >> 10 & 1023] + c[i & 1023];
        i64 y = a[j >> 20] + b[j >> 10 & 1023] + c[j & 1023];
        return x < y;
    };
    priority_queue<int, vector<int>, decltype(cmp)> pq(cmp);
    pq.push(1 << 20 | 1 << 10 | 1);
    while (K --) {
        int i = pq.top();
        pq.pop();
        i64 x = a[i >> 20] + b[i >> 10 & 1023] + c[i & 1023];
        printf("%lld\n", x);
        if (i >> 20 < A && (i >> 10 & 1023) == 1 && (i & 1023) == 1){
            pq.push(i + (1 << 20));
        }
        if ((i >> 10 & 1023) < B && (i & 1023) == 1) {
            pq.push(i + (1 << 10));
        }
        if ((i & 1023) < C) {
            pq.push(i + 1);
        }
    }
    return 0;
}