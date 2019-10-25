#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_LOG = 18;

int N, LOG, h[MAX_N];
int goa[MAX_N], gob[MAX_N]; //分别是A,B从i开始，开车一次可以到达哪里
int go[MAX_N][MAX_LOG];     //go[i][j]是从i开始，AB【各开】1<<j天可以到达的地方
int dis[MAX_N][MAX_LOG][2]; //dis[i][j][0]是从i到go[i][j]时A的总路程，dis[i][j][1]是B的总路程，可以证明不会爆int

void init_go() {
    //在set中加入四个“哨兵”数据，以免迭代器++和--时越界
    //假如h[N]=1e9, h[N-1]=-1e9，则“哨兵”的绝对值要大于3e9
    typedef set<pair<long long, int>> Ty;
    Ty s;
    s.insert(make_pair(-10000000000ll, 0));
    s.insert(make_pair(-100000000000ll, 0));
    s.insert(make_pair(10000000000ll, 0));
    s.insert(make_pair(100000000000ll, 0));
    //倒序插入(h[i],i)，同时计算最近和第二近
    for (int i = N; i >= 1; i --) {
        Ty::iterator l1, l2, r1, r2;
        l2 = s.insert(make_pair(h[i], i)).first;
        r2 = l2 --;
        l1 = l2 --;
        r1 = (++ r2) ++;
        //此时的顺序从小到大依次是  l2   l1   (h[i],i)   r1   r2
        //然后找最近和第二近的城市
        if (h[i] - l1->first <= r1->first - h[i]) {
            gob[i] = l1->second;
            if (h[i] - l2->first <= r1->first - h[i]) {
                goa[i] = l2->second;
            } else {
                goa[i] = r1->second;
            }
        } else {
            gob[i] = r1->second;
            if (h[i] - l1->first <= r2->first - h[i]) {
                goa[i] = l1->second;
            } else {
                goa[i] = r2->second;
            }
        }
    }
    //预处理倍增数组
    for (int i = N; i >= 1; i --) {
        int i1 = goa[i];
        int i2 = gob[i1];
        go[i][0] = i2;  //go[i][0]表示A,B各开一天
        dis[i][0][0] = !i1 ? 0 : abs(h[i1] - h[i]);
        dis[i][0][1] = !i2 ? 0 : abs(h[i2] - h[i1]);
        for (int j = 1; ; j ++) {
            int k = go[i][j - 1];
            go[i][j] = go[k][j - 1];
            dis[i][j][0] = dis[i][j - 1][0] + dis[k][j - 1][0];
            dis[i][j][1] = dis[i][j - 1][1] + dis[k][j - 1][1];
            if (!go[i][j]) {
                LOG = LOG < j - 1 ? j - 1 : LOG;
                break;
            }
        }
    }
}

//倍增计算从i开始，A,B加起来总路程不超过x时，A,B各开多远
void gogogo(int i, int x, int &xa, int &xb) {
    xa = 0;
    xb = 0;
    for (int j = LOG; j >= 0; j --) {   //先倍增
        if (go[i][j] && x >= dis[i][j][0] + dis[i][j][1]) {
            x -= dis[i][j][0] + dis[i][j][1];
            xa += dis[i][j][0];
            xb += dis[i][j][1];
            i = go[i][j];
        }
    }
    if (goa[i] && x >= abs(h[i] - h[goa[i]])) { //最后A可能再开一天
        xa += abs(h[i] - h[goa[i]]);
    }
}

//第一问
void task1() {
    int X0, ans_a = 0, ans_b = 1, ans_i = 0;
    scanf("%d", &X0);
    for (int i = 1; i <= N; i ++) {
        int xa, xb;
        gogogo(i, X0, xa, xb);
        //判断比值是否更小，写起来真麻烦
        long long tmp = 1ll * ans_a * xb - 1ll * xa * ans_b;
        if (!ans_i || !ans_b && (xb || h[ans_i] < h[i]) || xb && (tmp > 0 || tmp == 0 && h[ans_i] < h[i])) {
            ans_a = xa;
            ans_b = xb;
            ans_i = i;
        }
    }
    printf("%d\n", ans_i);
}

//第二问
void task2() {
    int M, s, x, xa, xb;
    scanf("%d", &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d", &s, &x);
        gogogo(s, x, xa, xb);
        printf("%d %d\n", xa, xb);
    }
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &h[i]);
    }
    init_go();
    task1();
    task2();
    return 0;
}