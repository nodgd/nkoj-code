#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <queue>

using namespace std;

FILE *fin, *fout;
void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

const int MAX_N = 200000 + 5;
const int MAX_M = 400000 + 5;

int N, M;
int elast[MAX_N];
struct Edge {
    int y, z, next, f;
} e[MAX_M];
long long dis[MAX_N], Dis[MAX_N];

void dijkstra() {
    for (int i = 1; i <= N; i ++) dis[i] = 1e18;
    dis[1] = 0;
    priority_queue<pair<long long,int>> pq;
    pq.push(make_pair(0ll, 1));
    while (pq.size()) {
        auto t = pq.top();
        pq.pop();
        int u = t.second;
        if (t.first != -dis[u]) continue;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (dis[v] > dis[u] + e[j].z) {
                dis[v] = dis[u] + e[j].z;
                pq.push(make_pair(-dis[v], v));
            }
        }
    }
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) judge_exit(0);

    fscanf(fin, "%d%d", &N, &M);
    for (int i = 1, j = 2; i <= M; i ++) {
        int x, y, z;
        fscanf(fin, "%d%d%d", &x, &y, &z);
        e[j].y = y, e[j].z = z, e[j].next = elast[x], elast[x] = j ++;
        e[j].y = x, e[j].z = z, e[j].next = elast[y], elast[y] = j ++;
    }
    dijkstra();
    for (int i = 1; i <= N; i ++) Dis[i] = dis[i];
    for (int i = 1, j; i < N; i ++) {
        if (fscanf(fout, "%d", &j) != 1) judge_exit(0);
        if (j < 1 || j > M || e[j << 1].f) judge_exit(0);
        e[j << 1].f = e[j << 1 | 1].f = 1;
    }
    for (int i = 1; i <= N; i ++) elast[i] = 0;
    for (int j = 2; j <= M * 2 + 1; j ++) {
        int x = e[j ^ 1].y;
        e[j].next = elast[x], elast[x] = j;
    }
    dijkstra();
    for (int i = 1; i <= N; i ++) {
        if (dis[i] != Dis[i]) judge_exit(0);
    }
    judge_exit(1);
    return 0;
}