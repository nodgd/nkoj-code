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
const int MAX_SEG = 40000000 + 5;
const int INF32 = 1e9 + 1e6;
const int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

int N, X, Y, ans;
struct People {
    int x, y, d;
    bool operator < (const People &b) const {
        return x < b.x || x == b.x && (y < b.y || y == b.y && d < b.d);
    } 
} p[MAX_N];
int pt[MAX_N];

// 沿着8个方向分别开线段树，存储一堆v，区间赋lz，查询max(lz-v)
int total;
struct SegmentNode {
    int ls, rs, lz, vm, dm;
} null, node[MAX_SEG];
#define mid (l + r >> 1)
struct SegmentTree {
    int root;
    SegmentTree() {
        root = 0;
    }
    void __update(int i) {
        int &vm = node[i].vm = -1;
        int &dm = node[i].dm = INF32;
        if (int j = node[i].ls) {
            vm = max(vm, node[j].vm);
            dm = min(dm, node[j].dm);
        }
        if (int j = node[i].rs) {
            vm = max(vm, node[j].vm);
            dm = min(dm, node[j].dm);
        }
    }
    void __insert(int &i, int l, int r, int mv) {
        if (i) {
            node[i].vm = max(node[i].vm, mv);
            node[i].dm = node[i].lz - node[i].vm;
        } else {
            node[i = ++ total] = (SegmentNode){0, 0, INF32, mv, INF32 - mv}; 
        }
        if (l == r) return;
        if (mv <= mid) {
            __insert(node[i].ls, l, mid, mv);
        } else {
            __insert(node[i].rs, mid + 1, r, mv);
        }
    }
    void __erase(int &i, int l, int r, int mv) {
        if (l == r) return (void)(i = 0);
        if (mv <= mid) {
            __erase(node[i].ls, l, mid, mv);
        } else {
            __erase(node[i].rs, mid + 1, r, mv);
        }
        __update(i);
        if (node[i].vm == -1) i = 0;
    }
    void __modify(int i, int l, int r, int mr, int mv) {
        if (!i) return;
        if (r <= mr) {
            node[i].lz = min(node[i].lz, mv);
            node[i].dm = node[i].lz - node[i].vm;
            return;
        }
        __modify(node[i].ls, l, mid, mr, mv);
        if (mid < mr) {
            __modify(node[i].rs, mid + 1, r, mr, mv);
        }
        __update(i);
    }
    void insert(int mv) {
        assert(0 <= mv && mv <= max(X, Y));
        __insert(root, 1, max(X, Y), mv);
    }
    void erase(int mv) {
        assert(0 <= mv && mv <= max(X, Y));
        __erase(root, 1, max(X, Y), mv);
    }
    void modify(int mr, int mv) {
        assert(0 <= mr && mr <= max(X, Y));
        __modify(root, 1, max(X, Y), mr, mv);
    }
    int query_min() {
        return !root ? INF32 : node[root].dm;
    }
    int query_pos() {
        int i = root, dm = node[i].dm, l = 1, r = max(X, Y);
        while (l < r) {
            if (node[i].ls && dm == node[node[i].ls].dm) {
                i = node[i].ls, r = mid;
            } else {
                i = node[i].rs, l = mid + 1;
            }
        }
        return l;
    }
};
map<int, SegmentTree> tr[8];
set<People> pq;//元素是线段树最值和线段树的编号，借用了结构体，并非表示人

// 将人排序，并给每个人确定方向
void init_people() {
    printf("init_people: \n");
    sort(p + 2, p + 1 + N);
    for (int i = 1; i <= N; i ++) {
        int x = p[i].x - p[1].x, y = p[i].y - p[1].y;
        p[i].d = y <= -x ? y >= x ? 0 : 2 : y >= x ? 6 : 4;
        printf("p[%d]=(%d,%d,%d)\n", i, p[i].x, p[i].y, p[i].d);
    }
    fflush(stdout);
}
// 把每个人加入到对应的线段树中
void init_tree() {
    for (int i = 2; i <= N; i ++) {
        if (p[i].d == 0) {
            tr[0][p[i].y].insert(p[i].x);
        } else if (p[i].d == 2) {
            tr[2][p[i].x].insert(p[i].y);
        } else if (p[i].d == 4) {
            tr[4][p[i].y].insert(X - p[i].x);
        } else {
            tr[6][p[i].x].insert(Y - p[i].y);
        }
        if (p[i].d == 0 || p[i].d == 2) {
            tr[1][p[i].y - p[i].x].insert(p[i].x);
        } else {
            tr[5][p[i].y - p[i].x].insert(X - p[i].x);
        }
        if (p[i].d == 0 || p[i].d == 6) {
            tr[7][p[i].x + p[i].y].insert(p[i].x);
        } else {
            tr[3][p[i].x + p[i].y].insert(X - p[i].x);
        }
    }
}
// 对一棵线段树进行单点删除，如果该线段树最优值变化则还要改全局pq
void erase_one(int ti, int ts, int mv) {
    int f0 = tr[ti][ts].query_min();
    tr[ti][ts].erase(mv);
    int f1 = tr[ti][ts].query_min();
    if (f0 == f1) return;
    if (ti & 1) f0 <<= 1, f1 <<= 1;
    if (f0 < INF32 >> 1) {
        pq.erase((People){f0, ti, ts});
    }
    if (f1 < INF32 >> 1) {
        pq.insert((People){f1, ti, ts});
    }
}
// 对一棵线段树进行区间修改，如果该线段树最优值变化则还要改全局pq
void modify_one(int ti, int ts, int mr, int mv) {
    int f0 = tr[ti][ts].query_min();
    tr[ti][ts].modify(mr, mv);
    int f1 = tr[ti][ts].query_min();
    if (f0 == f1) return;
    if (ti & 1) f0 <<= 1, f1 <<= 1;
    if (f0 < INF32 >> 1) {
        pq.erase((People){f0, ti, ts});
    }
    if (f1 < INF32 >> 1) {
        pq.insert((People){f1, ti, ts});
    }
}
// 然后用(x,y)这个人d时刻发病去更新他以后遇到的人
void update_one(int x, int y, int d) {
    if (d == 0) {
        erase_one(0, y, x);
        modify_one(4, y, X - x - d, X - x);
    } else if (d == 2) {
        erase_one(2, x, y);
        modify_one(6, x, Y - y - d, Y - y);
    } else if (d == 4) {
        erase_one(4, y, X - x);
        modify_one(0, y, x - d, x);
    } else if (d == 6) {
        erase_one(6, x, Y - y);
        modify_one(2, x, y - d, y);
    }
    if (d == 0 || d == 2) {
        erase_one(1, y - x, x);
        modify_one(5, y - x, X - x - d, X - x);
    } else {
        erase_one(5, y - x, X - x);
        modify_one(1, y - x, x + d, x);
    }
    if (d == 0 || d == 6) {
        erase_one(7, x + y, x);
        modify_one(3, x + y, X - x - d, X - x);
    } else {
        erase_one(3, x + y, X - x);
        modify_one(7, x + y, x + d, x);
    }
}
void solve() {
    init_people();
    init_tree();

    for (int i = 2; i <= N; i ++) {
        pt[i] = -1;
    }
    int res = 1;
    update_one(p[1].x, p[1].y, 0);
    while (pq.size()) {
        // 从pq里面摸一个东西出来
        auto tmp = *pq.begin();
        pq.erase(pq.begin());
        int tt = tmp.x, ti = tmp.y, ts = tmp.d;
        int tt_ = tr[ti][ts].query_min();
        if (ti & 1) tt_ *= 2;
        if (tt != tt_) continue;
        int tp = tr[ti][ts].query_pos(), x, y;
        
        // 利用线段树的编号和线段树内最优点的位置，还原发病的人是谁
        if (ti == 0) {
            x = tp, y = ts;
        } else if (ti == 2) {
            x = ts, y = tp;
        } else if (ti == 4) {
            x = X - tp, y = ts;
        } else if (ti == 6) {
            x = ts, y = Y - tp;
        } else if (ti == 1) {
            x = tp, y = ts + x;
        } else if (ti == 3) {
            x = X - tp, y = ts - x;
        } else if (ti == 5) {
            x = X = tp, y = ts + x;
        } else if (ti == 7) {
            x = tp, y = ts - x;
        }
        
        // 用这个病人去感染其他人，顺便检查一下合法性
        res ++;
        int i = lower_bound(p + 2, p + 1 + N, (People){x, y, 0}) - p;
        printf("solve: x=%d, y=%d\n", x, y);
        assert(p[i].x == x && p[i].y == y);
        assert(pt[i] == -1);
        pt[i] = tt + 1 >> 1;
        update_one(x, y, pt[i]);
    }
    ans = max(ans, res);    

    // 算完了一个方向，清空所有线段树，然后全体转90度
    total = 0;
    for (int i = 0; i < 8; i ++) {
        tr[i].clear();
    }
    for (int i = 1, t; i <= N; i ++) {
        t = p[i].x, p[i].x = Y - p[i].y, p[i].y = t;
    }
    swap(X, Y);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        p[i].x = read_int(), X = max(X, p[i].x + 1);
        p[i].y = read_int(), Y = max(Y, p[i].y + 1);
    }
    solve();
    solve();
    solve();
    solve();
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}