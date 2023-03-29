#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

mt19937 Rand(0x103b);

int N, M, Q;
vector<pair<int,int>> ve;
vector<vector<int>> vid;
vector<pair<int,int>> edge;
set<pair<int,int>> se;
set<pair<int,int>> sq;
int p[MAX_N];

bool add_edge(int x, int y) {
    if (x == y || se.count(make_pair(x, y))) {
        return false;
    }
    edge.push_back(make_pair(x, y));
    se.insert(make_pair(x, y));
    se.insert(make_pair(y, x));
    return true;
}

int main() {
    ve.push_back(make_pair(50, 1225));
    ve.push_back(make_pair(50, 1225));
    ve.push_back(make_pair(50, 1225));
    ve.push_back(make_pair(50, 300));
    ve.push_back(make_pair(50, 300));
    ve.push_back(make_pair(50, 300));
    ve.push_back(make_pair(50, 52));
    ve.push_back(make_pair(50, 52));
    ve.push_back(make_pair(50, 52));
    ve.push_back(make_pair(50, 50));
    ve.push_back(make_pair(50, 50));
    ve.push_back(make_pair(50, 50));
    for (int i = 1; i <= 20; i ++) {
        int v = Rand() % 3 + 3;
        int e = Rand() % 3 + v;
        e = min(e, v * (v - 1) / 2);
        ve.push_back(make_pair(v, e));
    }
    for (int i = 1; i <= 5; i ++) {
        ve.push_back(make_pair(2, 1));
    }
    shuffle(ve.begin(), ve.end(), Rand);
    vid.resize(ve.size());

    N = 1;
    for (int i = 0; i < (int)ve.size(); i ++) {
        int v = ve[i].first, e = ve[i].second;
        vid[i].push_back(Rand() % 3 == 0 ? 1 : N);
        for (int j = 1; j < v; j ++) {
            vid[i].push_back(++ N);
        }
        shuffle(vid[i].begin(), vid[i].end(), Rand);

        if (v <= 2) {
            add_edge(vid[i][0], vid[i][1]);
        } else {
            for (int j = 0; j < v; j ++) {
                add_edge(vid[i][j], vid[i][(j + 1) % v]);
            }
            for (int j = v; j < e; j ++) {
                while(1) {
                    int x = vid[i][Rand() % v];
                    int y = vid[i][Rand() % v];
                    if (x == y) continue;
                    if (se.count(make_pair(x, y))) continue;
                    add_edge(x, y);
                    break;
                }
            }
        }
    }
    
    M = edge.size();
    Q = 100000;
    printf("%d %d %d\n", N, M, Q);
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(edge.begin(), edge.end(), Rand);
    for (int i = 0; i < M; i ++) {
        int x = edge[i].first, y = edge[i].second;
        if (Rand() & 1) swap(x, y);
        printf("%d %d\n", p[x], p[y]);
    }
    for (int i = 0; i < Q; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        } while (x == y || sq.count(make_pair(x, y)));
        printf("%d %d\n", x, y);
        sq.insert(make_pair(x, y));
    }
    return 0;
}