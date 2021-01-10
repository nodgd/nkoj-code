#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200 + 5;

int N, K, ans;
int a[MAX_N][MAX_N];
struct Node {
    int x, i, j;
    Node(int i_, int j_) : i(i_), j(j_) {
        x = a[i][j];
    }
    inline bool operator < (const Node &p) const {
        return x < p.x;
    }
};
priority_queue<Node> pq;

int main() {
    int N, K;
    scanf("%d%d", &N, &K);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= i; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    pq.push(Node(1, 1));
    ans = 1e9;
    while (K --) {
        Node p = pq.top();
        pq.pop();
        ans = min(ans, p.x);
        a[p.i][p.j] = -1;
        if (p.i < N && (p.j == 1 || a[p.i][p.j - 1] == -1)) {
            pq.push(Node(p.i + 1, p.j));
        }
        if (p.i < N && (p.j == p.i || a[p.i][p.j + 1] == -1)) {
            pq.push(Node(p.i + 1, p.j + 1));
        }
    }
    printf("%d\n", ans);
    return 0;
}