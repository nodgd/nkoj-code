//SPFA，必须卡掉！
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_M = 300000 + 5;

int N, M;
int elast[MAX_N];
struct Edge { 
    int y, z, next;
} e[MAX_M];
i64 dis[MAX_N];
bool inq[MAX_N];
queue<int> q;

int main() {
    scanf("%d%d", &N, &M), N ++;
    for (int i = 1, x; i <= M; i ++) {
        scanf("%d%d%d", &x, &e[i].y, &e[i].z);
        if (e[i].y == 1) e[i].y = N;
        e[i].next = elast[x], elast[x] = i;
    }
    for (int i = 2; i <= N; i ++) dis[i] = 1e18;
    q.push(1);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        inq[x] = 0;
        for (int j = elast[x]; j; j = e[j].next) {
            int y = e[j].y;
            if (dis[y] > dis[x] + e[j].z) {
                dis[y] = dis[x] + e[j].z;
                if (!inq[y]) {
                    inq[y] = 1;
                    q.push(y);
                }
            }
        }
    }
    printf("%lld\n", dis[N] == 1e18 ? -1 : dis[N]);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}