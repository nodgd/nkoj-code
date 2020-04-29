#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 100000 + 5;

i64 N, K, D;
struct Point {
    i64 x[2];
    bool operator < (const Point &p) const {
        return x[D] < p.x[D];
    }
} p[MAX_N];

i64 Root;
struct KDTreeNode {
    Point p;        //切分点
    int d;          //切分的维度
    Point ld, ru;   //子树的矩形包围框的左下角、右上角
} node[MAX_N];

//建树需要一堆东西
#define umin(a, b) ((a) = (a) > (b) ? (b) : (a))
#define umax(a, b) ((a) = (a) < (b) ? (b) : (a))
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
i64 get_dis2(Point &a, Point &b) {    //计算两个点的距离
    i64 dx = a.x[0] - b.x[0];
    i64 dy = a.x[1] - b.x[1];
    return dx * dx + dy * dy;
}
i64 get_max_dis2(KDTreeNode &a, Point &b) {   //计算矩形到点的最远距离
    i64 dx = max(b.x[0] - a.ld.x[0], a.ru.x[0] - b.x[0]);
    i64 dy = max(b.x[1] - a.ld.x[1], a.ru.x[1] - b.x[1]);
    return dx * dx + dy * dy;
}
int q;                  //查询的点是p[q]
priority_queue<i64> pq; //查询的结果，小根堆(把距离取负数扔进去)
//priority_queue<i64, vector<i64>, greater<i64>> pq;  //标准的写法
void kdtree_query(int l, int r) {   //查询的二分搜索
    int i = l + r >> 1;
    if (l > r || q >= r ||          //空子树 或者 编号受限
        get_max_dis2(node[i], p[q]) <= -pq.top()) { //或者太近
        return;
    }
    if (q < i) {    //查询点p[q]，当前点node[i].p同时也是p[i]，只允许q < i
        i64 dis = get_dis2(node[i].p, p[q]);    //用当前的切分点更新答案
        if (-pq.top() < dis) {
            pq.pop();
            pq.push(-dis);
        }
    }
    int d = node[i].d;      //先搜索较远的一个子树
    if (p[q].x[d] < node[i].p.x[d]) {   //查询点更靠近左子树
        kdtree_query(i + 1, r);
        kdtree_query(l, i - 1);
    } else {
        kdtree_query(l, i - 1);
        kdtree_query(i + 1, r);
    }
}

int main() {
    scanf("%d%d", &N, &K);
    for (i64 i = 1; i <= N; i ++) {
        scanf("%d%d", &p[i].x[0], &p[i].x[1]);
    }
    Root = kdtree_build(1, N, 0);
    for (int i = 1; i <= K; i ++) {
        pq.push(0);
    }
    for (q = 1; q <= N; q ++) {
        kdtree_query(1, N);
    }
    printf("%lld\n", -pq.top());
    return 0;
}