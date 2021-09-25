#include <bits/stdc++.h>

using namespace std;

#ifdef ONLINE_JUDGE
extern "C" 
#endif
void allocate_tickets(vector<vector<int>> s);


const int MAX_N = 1500 + 5;

int N, M, K, lc[MAX_N], c[MAX_N], p[MAX_N];

struct Node {
    int i, j, v;
    Node() {}
    Node(int i_, int j_, int v_) : i(i_), j(j_), v(v_) {}
    bool operator < (const Node &t) const {
        return v < t.v;
    }
};

#ifdef ONLINE_JUDGE
extern "C" 
#endif
long long find_maximum(int K_, vector<vector<int>> a) {
    N = a.size(), M = a[0].size(), K = K_;
    long long ans = 0;
    priority_queue<Node> pq;
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < K; j ++) {
            ans -= a[i][j];
        }
        pq.push(Node(i, K - 1, a[i][K - 1] + a[i][M - 1]));
        lc[i] = K;
    }
    for (int i = 1; i <= N * K >> 1; i ++) {
        Node t = pq.top();
        pq.pop();
        ans += t.v;
        lc[t.i] = t.j;
        if (t.j --) {
            pq.push(Node(t.i, t.j, a[t.i][t.j] + a[t.i][M - K + t.j]));
        }
    }
    for (int i = 0; i < N; i ++) {
        p[i] = i, c[i] = 0;
        for (int j = 0; j < M; j ++) {
            a[i][j] = -1;
        }
    }
    for (int k = 0, n = N >> 1; k < K; k ++) {
        nth_element(p, p + n, p + N, [] (int i, int j) {
            return lc[i] - c[i] < lc[j] - c[j];
        });
        for (int i = 0; i < n; i ++) {
            a[p[i]][M - k - 1 + c[p[i]]] = k;
            a[p[i + n]][c[p[i + n]] ++] = k;
        }
    }

#ifdef ONLINE_JUDGE
    allocate_tickets(a);
#else
    printf("%d\n", ans);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }
#endif
    return ans;
}

#ifndef ONLINE_JUDGE
int main() {
    // vector<vector<int>> x = {
    //     {0, 2, 5},
    //     {1, 1, 3},
    // };
    vector<vector<int>> x = {
        {5, 9},
        {1, 4},
        {3, 6},
        {2, 7},
    };
    find_maximum(1, x);
    return 0;
}
#endif