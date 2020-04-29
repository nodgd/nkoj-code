#include <bits/stdc++.h>

using namespace std;

int main() {
    int N, M, K;
    queue<int> a, b;
    scanf("%d%d%d", &N, &M, &K);
    for (int i = 1; i <= N; i ++) {
        a.push(i);
    }
    for (int j = 1; j <= M; j ++) {
        b.push(j);
    }
    for (int k = 1; k <= K; k ++) {
        int i = a.front();
        a.pop();
        int j = b.front();
        b.pop();
        printf("%d %d\n", i, j);
        a.push(i);
        b.push(j);
    }
    return 0;
}