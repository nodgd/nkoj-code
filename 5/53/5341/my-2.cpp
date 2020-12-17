#include <bits/stdc++.h>

using namespace std;

int N, f[100005];

int main() {
    scanf("%d", &N);
    for (int i = 0; i < N; i ++) {
        f[i] = 1e9;
    }
    deque<int> q;
    f[1] = 1;
    q.push_back(1);
    while (!q.empty()) {
        int x = q.front();
        q.pop_front();
        int y = x * 10 % N;
        if (f[y] > f[x]) {
            f[y] = f[x];
            q.push_front(y);
        }
        y = (x + 1) % N;
        if (f[y] > f[x] + 1) {
            f[y] = f[x] + 1;
            q.push_back(y);
        }
    }
    printf("%d\n", f[0]);
    return 0;
}