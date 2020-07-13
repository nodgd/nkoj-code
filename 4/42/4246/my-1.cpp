#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_V = 900 + 15;
const int MAX_E = 10000 + 5;
const int INF32 = 1e9;
const i64 INF64 = 1e18;

int n, m, nr, nc;                           //n,m是读入的行数列数，nr,nc是横条和竖条的总数
int a[35][35], ar[35][35], ac[35][35];      //a[][]读入格子的类型，ar,ac分别是横条和竖条的编号

int sr[905][2], sc[905][2], va[35][35][2];  //sr[i][0]是第i个横条总和的原数值，sr[i][1]是第i个横条总和的修改代价

int S, T, SS, TT, V, E, Flow;
i64 Cost;
int elast[MAX_V], fio[MAX_V];
int dis[MAX_V], pre[MAX_V], inq[MAX_V];
struct Edge {
    int y, cap, cost, next;
} e[MAX_E];

inline void add_edge(int x, int y, int cap_d, int cap_u, int cost) {
    fio[x] -= cap_d;
    fio[y] += cap_d;
    if (cap_d < cap_u) {
        e[E].y = y;
        e[E].cap = cap_u - cap_d;
        e[E].cost = cost;
        e[E].next = elast[x];
        elast[x] = E ++;
        e[E].y = x;
        e[E].cap = 0;
        e[E].cost = -cost;
        e[E].next = elast[y];
        elast[y] = E ++;
    }
}

//ty=1: 能增广就增广，求出的是最小费用最大流
//ty=2: dis[T]<0才增广，求出的是最小费用可行流
bool spfa(int ty) { 
    for (int i = 1; i <= V; i ++) {
        dis[i] = INF32;
    }
    queue<int> q;
    q.push(S);
    dis[S] = 0;
    inq[S] = 1;
    while (q.size()) {
        int u = q.front();
        q.pop();
        inq[u] = 0;
        for (int j = elast[u]; j; j = e[j].next) {
            int v = e[j].y;
            if (e[j].cap && dis[v] > dis[u] + e[j].cost) {
                dis[v] = dis[u] + e[j].cost;
                pre[v] = j;
                if (!inq[v]) {
                    inq[v] = 1;
                    q.push(v);
                }
            }
        }
    }
    if (ty == 1 && dis[T] == INF32 || ty == 2 && dis[T] >= 0) {
        return false;
    }
    int f = INF32;
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        f = min(f, e[pre[v]].cap);
    }
    Flow += f;
    Cost += 1ll * f * dis[T];
    for (int v = T; v != S; v = e[pre[v] ^ 1].y) {
        e[pre[v]].cap -= f;
        e[pre[v] ^ 1].cap += f;
    }
    return true;
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i ++) {
        for (int j = 1; j <= m; j ++) {
            scanf("%d", &a[i][j]);
            if (a[i][j] == 4) { //读取格子类型，横条竖条分配编号
                ar[i][j] = a[i][j - 1] == 4 ? ar[i][j - 1] : ++ nr;
                ac[i][j] = a[i - 1][j] == 4 ? ac[i - 1][j] : ++ nc;
            }
        }
    }
    for (int k = 0; k <= 1; k ++) { //读取格子的原数值和修改代价
        for (int i = 1, x; i <= n; i ++) {
            for (int j = 1; j <= m; j ++) {
                if (a[i][j] == 1 || a[i][j] == 3) {
                    scanf("%d", &sc[ac[i + 1][j]][k]);
                }
                if (a[i][j] == 2 || a[i][j] == 3) {
                    scanf("%d", &sr[ar[i][j + 1]][k]);
                }
                if (a[i][j] == 4) {
                    scanf("%d", &va[i][j][k]);
                }
            }
        }
    }

    //经过上面的这坨读入之后，题目的网格结构就没用了！
    //开始上下界费用流建图
    S = nr + nc + 1, T = S + 1, E = 2;
    add_edge(T, S, 0, INF32, 0);        //上下界的T->S的容量inf的边
    for (int i = 1; i <= nr; i ++) {    //建立 S->横条节点 的边
        add_edge(S, i, sr[i][0], sr[i][0], 0);//上下界=原横条总和
        if (sr[i][1] != -1) {
            add_edge(S, i, 0, INF32, sr[i][1]);//改大
            add_edge(i, S, 0, INF32, sr[i][1]);//改小
        }
    }
    for (int j = 1; j <= nc; j ++) {    //建立 竖条节点->T 的边
        add_edge(nr + j, T, sc[j][0], sc[j][0], 0);
        if (sc[j][1] != -1) {
            add_edge(nr + j, T, 0, INF32, sc[j][1]);
            add_edge(T, nr + j, 0, INF32, sc[j][1]);
        }
    }
    for (int x = 1; x <= n; x ++) {
        for (int y = 1; y <= m; y ++) { //建立 横条->竖条 的边
            if (a[x][y] == 4) { 
                int i = ar[x][y], j = ac[x][y];
                add_edge(i, nr + j, va[x][y][0], va[x][y][0], 0);           //上下界=原数值
                if (va[x][y][1] != -1) {
                    add_edge(i, nr + j, 0, INF32, va[x][y][1]);             //改大
                    add_edge(nr + j, i, 0, va[x][y][0] - 1, va[x][y][1]);   //改小
                }
            }
        }
    }

    //上下界费用流的【原图】建好了
    //开始建立带有超级源超级汇的图
    S = nr + nc + 3, T = S + 1, V = T;
    int flow_0 = 0;//超级源的出边容量总和
    for (int i = 1; i <= T; i ++) { //枚举每个点，要么连超级源，要么连超级汇
        if (fio[i] > 0) {
            flow_0 += fio[i];
            add_edge(S, i, 0, fio[i], 0);
        } else if (fio[i] < 0) {
            add_edge(i, T, 0, -fio[i], 0);
        }
    }
    //这道题求：最小费用可行流
    //先跑可行流，验证可行性：必须要让超级源超级汇的边全部满流
    //从超级源SS到超级汇TT的 最小费用最大流
    while (spfa(1));
    if (Flow != flow_0) {
        printf("-1\n");
        return 0;
    }
    Flow = e[3].cap;    //此时从S到T的实际流量 = T->S这条边的反边容量

    //判完可行流之后，删边
    e[2].cap = e[3].cap = 0;    //T->S容量inf的那条边
    for (int j = elast[S]; j; j = e[j].next) {
        e[j].cap = e[j ^ 1].cap = 0;
    }
    for (int j = elast[T]; j; j = e[j].next) {
        e[j].cap = e[j ^ 1].cap = 0;
    }
    //上下界的工作做完了，无论怎么跑都是可行流。
    //再跑S到T的最小费用可行流（甚至可能是从T到S的退流操作）
    S = nr + nc + 1, T = S + 1;
    while (spfa(2));
    swap(S, T);
    while (spfa(2));
    printf("%lld\n", Cost);
    return 0;
}