#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;

int N, M, D;
struct Point {
    int x[2];
    bool operator <(const Point &p) const {
        return x[D] < p.x[D];
    }
} p[MAX_N];

int Root;
struct KDTreeNode {
    Point p, ld, ru;
    int d;              //切分维度

    int val;            //当前节点的权值
    int sum, size;      //子树总和、子树节点数
    int son[2];         //儿子的编号
    int mul, add;       //lazy标记

    void modify(int m, int a) { //子树修改: 修改当前节点 + 打标记
        val = val * m + a;
        sum = sum * m + a * size;
        mul = mul * m;
        add = add * m + a;
    }
} node[MAX_N];

//构建K-D Tree
#define umin(a, b) (a = a > b ? b : a)
#define umax(a, b) (a = a < b ? b : a)
void update_range(KDTreeNode &a, KDTreeNode &b) {
    umin(a.ld.x[0], b.ld.x[0]);
    umin(a.ld.x[1], b.ld.x[1]);
    umax(a.ru.x[0], b.ru.x[0]);
    umax(a.ru.x[1], b.ru.x[1]);
}
int kdtree_build(int l, int r, int d) {
    int i = l + r >> 1;
    node[i].d = D = d;
    nth_element(p + l, p + i, p + r + 1);
    node[i].p = node[i].ld = node[i].ru = p[i];
    node[i].size = r - l + 1;
    node[i].mul = 1;
    if (l < i) {
        node[i].son[0] = kdtree_build(l, i - 1, d ^ 1);
        update_range(node[i], node[node[i].son[0]]);
    }
    if (i < r) {
        node[i].son[1] = kdtree_build(i + 1, r, d ^ 1);
        update_range(node[i], node[node[i].son[1]]);
    }
    return i;
}

void kdtree_pushdown(int i) {
    int m = node[i].mul, a = node[i].add, s;
    node[i].mul = 1;
    node[i].add = 0;
    if (s = node[i].son[0]) {
        node[s].modify(m, a);
    }
    if (s = node[i].son[1]) {
        node[s].modify(m, a);
    }
}

//修改和查询
Point ld, ru;   //本次修改和查询的范围
bool check(Point &a, Point &b) {    //判断a在b的左下方
    return a.x[0] <= b.x[0] && a.x[1] <= b.x[1];
}
void kdtree_modify(int l, int r, int mul, int add) {
    int i = l + r >> 1;
    if (l > r ||    //空子树
        !check(node[i].ld, ru) || !check(ld, node[i].ru)) { //无交集
        return;
    }
    if (check(ld, node[i].ld) && check(node[i].ru, ru)) {   //被完全包含
        node[i].modify(mul, add);
        return;
    }
    if (check(ld, node[i].p) && check(node[i].p, ru)) { //node[i].p要修改
        node[i].val = node[i].val * mul + add;
    }
    kdtree_pushdown(i);
    kdtree_modify(l, i - 1, mul, add);
    kdtree_modify(i + 1, r, mul, add);
    node[i].sum = node[i].val + 
        node[node[i].son[0]].sum + 
        node[node[i].son[1]].sum;
}
int kdtree_query(int l, int r) {
    int i = l + r >> 1;
    if (l > r ||    //空子树
        !check(node[i].ld, ru) || !check(ld, node[i].ru)) { //无交集
        return 0;
    }
    if (check(ld, node[i].ld) && check(node[i].ru, ru)) {   //被完全包含
        return node[i].sum;
    }
    int res = 0;
    if (check(ld, node[i].p) && check(node[i].p, ru)) { //node[i].p在范围内
        res += node[i].val;
    }
    kdtree_pushdown(i);
    res += kdtree_query(l, i - 1);
    res += kdtree_query(i + 1, r);
    return res;
}


int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        p[i].x[0] = i;
        scanf("%d", &p[i].x[1]);
    }
    Root = kdtree_build(1, N, 0);
    for (int i = 1; i <= M; i ++) {
        int op, l, r, x, y;
        scanf("%d%d%d", &op, &l, &r);
        if (op < 2) {
            scanf("%d%d", &x, &y);
        }
        if (op == 0 || op == 2) {   //标号在[l,r]，标识符在[1,N]
            ld.x[0] = l;    ru.x[0] = r;
            ld.x[1] = 1;    ru.x[1] = N;
        } else {
            ld.x[0] = 1;    ru.x[0] = N;
            ld.x[1] = l;    ru.x[1] = r;
        }
        if (op < 2) {
            kdtree_modify(1, N, x, y);
        } else {
            int res = kdtree_query(1, N);
            printf("%d\n", res & 536870911);
        }
    }
    return 0;
}