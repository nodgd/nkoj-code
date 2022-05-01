#include <bits/stdc++.h>

using namespace std;

const int MAX_M = 300 + 5;
const int MAX_N = 300 * 4 + 5;

int T, M, ans;
struct Edge {
    int x, y, z;
    Edge() : x(0), y(0), z(0) {}
    Edge(int x_, int y_, int z_) : x(x_), y(y_), z(z_) {}
    inline bool operator == (const Edge &t) const {
        return x == t.x && y == t.y || x == t.y && y == t.x;
    }
};
Edge ea[MAX_M], eb[MAX_M];
int N, vr[MAX_N];
int vis[MAX_N], vis_;
int fath[MAX_N], deg[MAX_N];
map<int,int> edge[MAX_N];

int get_fath(int x) {
    return fath[x] == x ? x : fath[x] = get_fath(fath[x]);
}
int get_id(Edge e) {
    return e.z << 1 | e == eb[e.z];
}
bool check2(Edge e0) {
    vis[get_id(e0)] = vis_;
    if (deg[e0.x] + deg[e0.y] == 0) {
        deg[e0.x] ++;
        deg[e0.y] ++;
        edge[e0.x][e0.y] = e0.z;
        edge[e0.y][e0.x] = e0.z;
        return 1;
    }
    if (deg[e0.x] >= 2 || deg[e0.y] >= 2) {
        return 0;
    }
    if (deg[e0.x] == 0) {
        swap(e0.x, e0.y);
    }
    if (deg[e0.y] == 0) {
        auto i1 = edge[e0.x].begin();
        Edge e1 = Edge(e0.x, i1->first, i1->second);
        Edge e2 = e1 == ea[e1.z] ? eb[e1.z] : ea[e1.z];
        if (vis[get_id(e2)] != vis_ && check2(e2)) {
            deg[e0.x] ++;
            deg[e0.y] ++;
            edge[e0.x][e0.y] = e0.z;
            edge[e0.y][e0.x] = e0.z;
            return 1;
        }
    } else {
        auto i1 = edge[e0.x].begin();
        Edge e1 = Edge(e0.x, i1->first, i1->second);
        Edge e2 = e1 == ea[e1.z] ? eb[e1.z] : ea[e1.z];
        auto i3 = edge[e0.y].begin();
        Edge e3 = Edge(e0.y, i3->first, i3->second);
        Edge e4 = e3 == ea[e3.z] ? eb[e3.z] : ea[e3.z];
        if (vis[get_id(e2)] != vis_ && vis[get_id(e4)] != vis_ && check2(e2) && check(e4)) {
            deg[e0.x] ++;
            deg[e0.y] ++;
            edge[e0.x][e0.y] = e0.z;
            edge[e0.y][e0.x] = e0.z;
            return 1;
        }
    }
    return 0;
}
bool check1(Edge e0) {
    if (deg[e0.x] == 0 || deg[e0.y] == 0) {
        deg[e0.x] ++;
        deg[e0.y] ++;
        edge[e0.x][e0.y] = e0.z;
        edge[e0.y][e0.x] = e0.z;
        return 1;
    }
    if ()
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &M);
        for (int i = 1, k = 1; i <= M; i ++) {
            scanf("%d%d", &ea[i].x, &ea[i].y);
            vr[k ++] = ea[i].x;
            vr[k ++] = ea[i].y;
            scanf("%d%d", &eb[i].x, &eb[i].y);
            vr[k ++] = eb[i].x;
            vr[k ++] = eb[i].y;
            ea[i].z = eb[i].z = i;
        }
        sort(vr + 1, vr + 1 + M * 4);
        N = unique(vr + 1, vr + 1 + M * 4) - vr - 1;
        for (int i = 1; i <= M; i ++) {
            ea[i].x = lower_bound(vr + 1, vr + 1 + N, ea[i].x) - vr;
            ea[i].y = lower_bound(vr + 1, vr + 1 + N, ea[i].y) - vr;
            eb[i].x = lower_bound(vr + 1, vr + 1 + N, eb[i].x) - vr;
            eb[i].y = lower_bound(vr + 1, vr + 1 + N, eb[i].y) - vr;
        }
        for (int i = 1; i <= N; i ++) {
            fath[i] = i;
            deg[i] = 0;
            edge[i].clear();
        }
        ans = 0;
        for (int i = 1; i <= M; i ++) {
            vis_ ++;
            if (check2(ea[i])) {
                ans += 2;
                continue;
            }
            vis_ ++;
            if (check2(eb[i])) {
                ans += 2;
                continue;
            }
            vis_ ++;
            if (check1(ea[i])) {
                ans += 1;
                continue;
            }
            vis_ ++;
            if (check2(eb[i])) {
                ans += 1;
                continue;
            }


            int fab = check(a, b);
            int fcd = check(c, d);
            
            // if (!deg[a] && !deg[b]) {
            //     add_edge(a, b, i);
            //     ans += 2;
            // } else if (!deg[c] && !deg[d]) {
            //     add_edge(c, d, i);
            //     ans += 2;
            // } else {

            //     if (!deg[a] || !deg[b]) {
            //         add_edge(a, b, i);
            //     } else if (!deg[c] || !deg[d]) {
            //         add_edge(c, d, i);
            //     } else if (expend(a, b, i)) {

            //     } else if (expend(c, d, i)) {

            //     }
            // }
        }

        printf("%d\n", ans);
        id.clear();
    }
    return 0;
}