#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
long long ans;
int fath[MAX_N], son[MAX_N], bro[MAX_N], lead[MAX_N];
struct LeftistNode {
    int val;    //薪水
    int dis, ls, rs;
} node[MAX_N];

struct LeftistTree {
    int root;
    int sum, count; //总薪水、总人数
    int merge(int i, int j) {
        if (!i || !j) {
            return i + j;
        }
        if (node[i].val < node[j].val) {
            swap(i, j);
        }
        node[i].rs = merge(node[i].rs, j);
        if (node[node[i].ls].dis < node[node[i].rs].dis) {
            swap(node[i].ls, node[i].rs);
        }
        node[i].dis = node[node[i].rs].dis + 1;
        return i;
    }
    void join(LeftistTree &t) {
        root = merge(root, t.root);
        sum += t.sum;
        count += t.count;
        while (sum > M) {   //合并完维护一下，保证总薪水不超过上限
            sum -= node[root].val;
            count --;
            root = merge(node[root].ls, node[root].rs);
        }
    }
} tr[MAX_N];

void dfs(int u) {
    tr[u].root = u;
    tr[u].sum = node[u].val;
    tr[u].count = 1;
    for (int v = son[u]; v; v = bro[v]) {
        dfs(v);
        tr[u].join(tr[v]);
    }
    ans = max(ans, 1ll * lead[u] * tr[u].count);
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1, fa; i <= N; i ++) {
        scanf("%d%d%d", &fa, &node[i].val, &lead[i]);
        bro[i] = son[fa];
        son[fa] = i;
    }
    dfs(son[0]);
    printf("%lld\n", ans);
    return 0;
}