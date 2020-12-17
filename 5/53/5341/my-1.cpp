#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int INF32 = 1e9;

int N;
int f[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        f[i] = INF32;
    }
    priority_queue<pair<int,int>> pq;
    for (int i = 1; i < 10; i ++) {
        int j = i % N;
        f[j] = min(f[j], i);
        pq.push(make_pair(-f[j], j));
    }
    while (pq.size()) {
        auto tmp = pq.top();
        pq.pop();
        int x = tmp.second;
        if (-tmp.first != f[x]) continue;
        for (int i = 0; i < 10; i ++) {
            int y = (x * 10 + i) % N;
            if (f[y] > f[x] + i) {
                f[y] = f[x] + i;
                pq.push(make_pair(-f[y], y));
            }
        }
    }
    printf("%d\n", f[0]);
    return 0;
}