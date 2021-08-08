#include <bits/stdc++.h>

using namespace std;

vector<int> dist, tag;
vector<vector<int>> graph;
int mind = 1e9, n;

void DFS(int node, int par, int dep, vector<int>& eq) {
    // assert(dist[node] == dep + mind);
    if (dep == mind) 
        eq.push_back(node);
    else if (dep < mind) 
        tag[node] = n;
    else 
        tag[node] = n + 1;
    for (auto vec : graph[node])
        if (vec != par)
            DFS(vec, node, dep + 1, eq);
}

int main() {
    ios::sync_with_stdio(false);
    cin >> n;
    graph.assign(n, {});
    dist.assign(n, -1);
    tag.assign(n, -1);
    for (int i = 1; i < n; ++i) {
        int a, b; cin >> a >> b; --a; --b;
        graph[a].push_back(b);
        graph[b].push_back(a);
    }
    vector<int> centers;
    dist.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> dist[i];
        if (dist[i] < mind) {
            mind = dist[i];
            centers.clear();
        }    
        if (dist[i] == mind) 
            centers.push_back(i);
    }

    vector<int> eq;
    int csz = centers.size();
    assert(csz <= 2);
    if (csz == 1) {
        tag[centers[0]] = n;
        for (auto vec : graph[centers[0]]) {
            eq.clear();
            DFS(vec, centers[0], 1, eq);
            for (auto y : eq)
                tag[y] = eq.size();
        }
    } else {
        int a = centers[0], b = centers[1];
        for (int it = 0; it < 2; ++it) {
            eq.clear();
            DFS(a, b, 1, eq);
            for (auto y : eq)
                tag[y] = eq.size();
            swap(a, b);
        }
    }
    
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) {
        return make_pair(tag[a], a) < make_pair(tag[b], b);
    });

    for (auto x : order) 
        cout << x + 1 << " "; 
    cout << endl;

    return 0;
}
