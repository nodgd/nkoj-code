#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;
const int MAX_LEFTIST = 30000000;

int N, M, lastans;
int total_node, root[MAX_N];
struct LeftistNode {
    int val, dis, ls, rs;
} node[MAX_LEFTIST];

int merge(int i, int j) {
    if (!i || !j) {
        return i + j;
    }
    if (node[i].val < node[j].val) {
        swap(i, j);
    }
    int k = ++ total_node;
    node[k] = node[i];
    node[k].rs = merge(node[k].rs, j);
    if (node[node[k].ls].dis < node[node[k].rs].dis) {
        swap(node[k].ls, node[k].rs);
    }
    node[k].dis = node[node[k].rs].dis + 1;
    return k;
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &node[i].val);
        node[i].dis = 1;
        root[i] = i;        //第i个版本的左偏树，只有node[i]一个节点
    }
    total_node = N;
    for (int i = 1; i <= M; i ++) {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        x ^= lastans;
        y ^= lastans;
        if (op == 1) {
            x = root[x];
            y = root[y];    //抓出根节点
            printf("%d %d\n", node[x].val, node[y].val);
            lastans = node[y].val;
            if (node[x].val != node[y].val) {   //如果要打架
                int a = ++ total_node;
                node[a].val = node[x].val >> 1;
                node[a].dis = 1;
                x = merge(node[x].ls, node[x].rs);
                x = merge(x, a);
                int b = ++ total_node;
                node[b].val = node[y].val >> 1;
                node[b].dis = 1;
                y = merge(node[y].ls, node[y].rs);
                y = merge(y, b);
            }
            root[N + i] = merge(x, y);
        } else {
            x = root[x];
            printf("%d\n", node[x].val);
            lastans = node[x].val;
            int a = ++ total_node;
            node[a] = node[x];  //新的左偏树和旧的左偏树形态完全相同，只是换了个新根节点
            node[a].val += y;
            root[N + i] = a;
        }
    }
    return 0;
}