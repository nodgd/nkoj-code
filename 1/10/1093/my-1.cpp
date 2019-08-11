#include <cstdio>
#include <vector>
#include <tuple>

using namespace std;

int main() {
    const int MAX_N = 2000 + 5;
    int N, M;
    vector<tuple<int, int, int>> e;
    static int elast[MAX_N];
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        elast[i] = -1;
    }
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        e.push_back(make_tuple(y, z, elast[x]));
        elast[x] = e.size() - 1;
        e.push_back(make_tuple(x, z, elast[y]));
        elast[y] = e.size() - 1;
    }
    int st, en;
    scanf("%d%d", &st, &en);
    static double dis[MAX_N];
    static bool dis_ok[MAX_N];
    for (int i = 1; i <= N; i ++) {
        dis[i] = 1e100;
    }
    dis[en] = 100;
    for (int i = 1; i < N; i ++) {
        int u = -1;
        double t = 1e100;
        for (int j = 1; j <= N; j ++) {
            if (!dis_ok[j] && t > dis[j]) {
                t = dis[j];
                u = j;
            }
        }
        dis_ok[u] = true;
        if (u == st) {
            break;
        }
        for (int j = elast[u]; j >= 0; j = get<2>(e[j])) {
            double t = dis[u] * 100.0 / (100.0 - get<1>(e[j]));
            if (dis[get<0>(e[j])] > t) {
                dis[get<0>(e[j])] = t;
            }
        }
    }
    printf("%.8lf\n", dis[st]);
    return 0;
}