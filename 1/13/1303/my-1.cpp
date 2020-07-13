#include <bits/stdc++.h>

using namespace std;

int N, M;
int dis[405];
char mp[405];

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 0; i < N; i ++) {
        scanf("%s", mp + i * M);
    }
    for (int i = 0; i < N * M; i ++) {
        dis[i] = 2333;
    }
    deque<int> q;
    for (int j = 0; j < M; j ++) {
        q.push_back(j);
        dis[j] = 1;
    }
    while (q.size()) {
        int x = q.front(), y;
        q.pop_front();
        if (x / M == N - 1) {
            printf("%d\n", dis[x]);
            break;
        }
        if ((y = x + M) < N * M && dis[y] > dis[x] + (mp[y] != mp[x])) {
            if (mp[y] != mp[x]) {
                dis[y] = dis[x] + 1;
                q.push_back(y);
            } else {
                dis[y] = dis[x];
                q.push_front(y);
            }
        }
        if ((y = x + 1) % M && dis[y] > dis[x] + (mp[y] != mp[x])) {
            if (mp[y] != mp[x]) {
                dis[y] = dis[x] + 1;
                q.push_back(y);
            } else {
                dis[y] = dis[x];
                q.push_front(y);
            }
        }
        if (x % M && (y = x - 1) && dis[y] > dis[x] + (mp[y] != mp[x])) {
            if (mp[y] != mp[x]) {
                dis[y] = dis[x] + 1;
                q.push_back(y);
            } else {
                dis[y] = dis[x];
                q.push_front(y);
            }
        }
        if ((y = x - M) >= 0 && dis[y] > dis[x] + (mp[y] != mp[x])) {
            if (mp[y] != mp[x]) {
                dis[y] = dis[x] + 1;
                q.push_back(y);
            } else {
                dis[y] = dis[x];
                q.push_front(y);
            }
        }
    }
    return 0;
}