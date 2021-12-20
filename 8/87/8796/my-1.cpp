#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

const int MAX_N = 100000 + 5;
const int MAX_SEG = 1 << 18 | 5;

int N, X, Y;
struct Point {
    int x, y;
} p[MAX_N];
int px[MAX_N], xp[MAX_N];   //排第i的点是p[px[i]]   p[i]排第xp[i]
int py[MAX_N], yp[MAX_N];   //排第i的点是p[py[i]]   p[i]排第yp[i]
int pg[MAX_N];              //p[i]在第pg[i]组

int G;
vector<int> gp[MAX_N];      //按顺序存每组的点
int gd[MAX_N];              //gd=0:环  gd=0/1:链和方向(0:平行于x, 1:平行于y)
queue<int> gq;              //BFS的队列

struct Segment {
    int x1, y1, x2, y2;
} s[MAX_N];                 //所有线段
int S, sg[MAX_N];           //每条线段属于哪一组

struct SegmentTree {
    set<pair<int,int>> node[MAX_SEG];
    set<pair<int,int>>:: iterator it;
    void insert(int i, int l, int r, int ml, int mr, int mt, int mk) {
        if (ml <= l && r <= mr) return (void)node[i].insert(make_pair(mt, mk));
        int mid = l + r >> 1;
        if (ml <= mid) insert(i << 1, l, mid, ml, mr, mt, mk);
        if (mr >= mid + 1) insert(i << 1 | 1, mid + 1, r, ml, mr, mt, mk);
    }
    void erase(int i, int l, int r, int ml, int mr, int mt, int mk) {
        if (ml <= l && r <= mr) return (void)node[i].erase(make_pair(mt, mk));
        int mid = l + r >> 1;
        if (ml <= mid) erase(i << 1, l, mid, ml, mr, mt, mk);
        if (mr >= mid + 1) erase(i << 1 | 1, mid + 1, r, ml, mr, mt, mk);
    }
    int query(int i, int l, int r, int qp, int ql, int qr) {
        it = node[i].lower_bound(make_pair(ql, 0));
        if (it != node[i].end() && it->first <= qr) return it->second;
        if (l == r) return 0;
        int mid = l + r >> 1;
        return qp <= mid ? 
        query(i << 1, l, mid, qp, ql, qr) :
        query(i << 1 | 1, mid + 1, r, qp, ql, qr);
    }
} tr[2];    // tr[0]放平行于x的线段，tr[1]放平行于y的线段

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        X = max(X, p[i].x = read_int());
        Y = max(Y, p[i].y = read_int());
        px[i] = py[i] = i;
    }

    // 预处理两种排序的双射，可以O(1)查询上下左右某一个方向的第一个
    sort(px + 1, px + 1 + N, [] (int i, int j) {
        return p[i].x < p[j].x || p[i].x == p[j].x && p[i].y < p[j].y;
    });
    sort(py + 1, py + 1 + N, [] (int i, int j) {
        return p[i].y < p[j].y || p[i].y == p[j].y && p[i].x < p[j].x;
    });
    for (int i = 1; i <= N; i ++) {
        xp[px[i]] = yp[py[i]] = i;
    }
    auto find_neighbor = [] (int i, int d) { // d=0:查x相等  1:查y相等
        if (d == 0) {
            if (xp[i] > 1 && p[px[xp[i] - 1]].x == p[i].x) return px[xp[i] - 1];
            if (xp[i] < N && p[px[xp[i] + 1]].x == p[i].x) return px[xp[i] + 1];
        } else {
            if (yp[i] > 1 && p[py[yp[i] - 1]].y == p[i].y) return py[yp[i] - 1];
            if (yp[i] < N && p[py[yp[i] + 1]].y == p[i].y) return py[yp[i] + 1];
        }
        return 0;
    };

    // 给每个点进行分组
    auto make_segment = [] (int i, int j) {
        Segment s;
        s.x1 = min(p[i].x, p[j].x);
        s.x2 = max(p[i].x, p[j].x);
        s.y1 = min(p[i].y, p[j].y);
        s.y2 = max(p[i].y, p[j].y);
        return s;
    };
    for (int i = 1; i <= N; i ++) {
        if (pg[i]) continue;
        // 找点
        gp[++ G].push_back(i), pg[i] = G;
        for (int j = i, d = 0; (j = find_neighbor(j, d)) && !pg[j]; d ^= 1) {
            gp[G].push_back(j), pg[j] = G;
        }
        reverse(gp[G].begin(), gp[G].end());
        for (int j = i, d = 1; (j = find_neighbor(j, d)) && !pg[j]; d ^= 1) {
            gp[G].push_back(j), pg[j] = G;
        }
        if (gp[G].size() & 1) printf("NE\n"), exit(0);
        // 定方向且给环找线段
        int j1 = gp[G].front(), j2 = gp[G].back();
        if (gp[G].size() > 2 && (p[j1].x  == p[j2].x || p[j1].y == p[j2].y)) {
            gd[G] = 2;
            s[++ S] = make_segment(j1, j2), sg[S] = G;
            for (int j = 0; j + 1 < (int) gp[G].size(); j ++) {
                s[++ S] = make_segment(gp[G][j], gp[G][j + 1]), sg[S] = G;
            }
        } else {
            gq.push(G);
            gd[G] = p[gp[G][0]].x != p[gp[G][1]].x;
            for (int j = 0; j < (int) gp[G].size(); j += 2) {
                s[++ S] = make_segment(gp[G][j], gp[G][j + 1]), sg[S] = G;
            }
        }
    }

    //把环的线段放进线段树套set
    for (int i = 1; i <= S; i ++) {
        // printf("insert: i=%d, (%d,%d)-(%d,%d)\n", i, s[i].x1, s[i].y1, s[i].x2, s[i].y2);
        s[i].x1 != s[i].x2 ?
        tr[0].insert(1, 1, X, s[i].x1, s[i].x2, s[i].y1, i) :
        tr[1].insert(1, 1, Y, s[i].y1, s[i].y2, s[i].x1, i);
    }

    //以连通块为单位BFS，枚举线段找到相交的线段，从线段树套set里面删除并检查该连通块的状态
    while (gq.size()) {
        int u = gq.front();
        gq.pop();
        for (int i = 0; i < (int)gp[u].size(); i += 2) {
            Segment si = make_segment(gp[u][i], gp[u][i + 1]);
            while (1) {
                int t = si.x1 != si.x2 ?
                tr[1].query(1, 1, Y, si.y1, si.x1, si.x2) : 
                tr[0].query(1, 1, X, si.x1, si.y1, si.y2), v = sg[t];
                if (!t) break;
                s[t].x1 != s[t].x2 ? 
                tr[0].erase(1, 1, X, s[t].x1, s[t].x2, s[t].y1, t) :
                tr[1].erase(1, 1, Y, s[t].y1, s[t].y2, s[t].x1, t);
                if (gd[u] + gd[v] == 1) {
                    printf("NE\n"), exit(0);
                } else if (gd[v] == 2) {
                    gq.push(v);
                    gd[v] = gd[u];
                    if (gd[v] ^ p[gp[v][0]].x != p[gp[v][1]].x) {
                        gp[v].push_back(gp[v].front());
                        gp[v].erase(gp[v].begin());
                    }
                }
            }
        }
    }

    //输出答案
    printf("DA\n");
    for (int i = 1; i <= G; i ++) {
        if (gd[i] == 2 && p[gp[i][0]].x == p[gp[i][1]].x) {
            gp[i].push_back(gp[i].front());
            gp[i].erase(gp[i].begin());
        }
        for (int j = 0; j < (int) gp[i].size(); j += 2) {
            printf("%d %d\n", gp[i][j], gp[i][j + 1]);
        }
    }
    return 0;
}