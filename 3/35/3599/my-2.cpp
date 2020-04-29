#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 50000 + 5;

int N, D;
struct Point {
    int x[2];
    bool operator < (const Point &p) const {
        return x[D] < p.x[D];
    }
} p[MAX_N];

int Root;
struct KDTreeNode {
    Point p;        //切分点
    int d;          //切分的维度
    Point ld, ru;   //子树的矩形包围框的左下角、右上角
} node[MAX_N];

//建树需要一堆东西
#define umin(a, b) ((a) = (a) > (b) ? (b) : (a))
#define umax(a, b) ((a) = (a) < (b) ? (b) : (a))
#define max(a, b, c) (a > b ? a > c ? a : c : b > c ? b : c)
void update_range(KDTreeNode &a, const KDTreeNode &b) { //用b的矩形框更新a的矩形框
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
    if (l < i) {
        int ls = kdtree_build(l, i - 1, d ^ 1);
        update_range(node[i], node[ls]);
    }
    if (i < r) {
        int rs = kdtree_build(i + 1, r, d ^ 1);
        update_range(node[i], node[rs]);
    }
    return i;
}

//查询要用到的一堆东西
long long get_dis2(Point &a, Point &b) {    //计算两个点的距离
    int dx = a.x[0] - b.x[0];
    int dy = a.x[1] - b.x[1];
    return 1ll * dx * dx + 1ll * dy * dy;
}
long long get_min_dis2(KDTreeNode &a, Point &b) {   //计算矩形到点的最近距离
    int dx = max(b.x[0] - a.ru.x[0], a.ld.x[0] - b.x[0], 0);
    int dy = max(b.x[1] - a.ru.x[1], a.ld.x[1] - b.x[1], 0);
    return 1ll * dx * dx + 1ll * dy * dy;
}
int q;          //查询的点是p[q]
long long ans;  //当前的最大值
void kdtree_query(int l, int r) {   //查询的二分搜索
    int i = l + r >> 1;
    if (l > r || get_min_dis2(node[i], p[q]) >= ans) { //空子树或者太远
        return;
    }
    long long dis = get_dis2(node[i].p, p[q]);  //用当前的切分点更新答案
    ans = q != i && dis < ans ? dis : ans;
    int d = node[i].d;
    if (p[q].x[d] < node[i].p.x[d]) {   //查询点更靠近左子树
        kdtree_query(l, i - 1);
        kdtree_query(i + 1, r);
    } else {
        kdtree_query(i + 1, r);
        kdtree_query(l, i - 1);
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &p[i].x[0], &p[i].x[1]);
    }
    Root = kdtree_build(1, N, 0);
    ans = 2e18;
    for (q = 1; q <= N; q ++) {
        kdtree_query(1, N);
    }
    printf("%.2lf\n", sqrt(ans));
    return 0;
}