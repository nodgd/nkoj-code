#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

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

typedef long long i64;

const int MAX_N = 150000 + 5;
const int MAX_M = 30000 + 5;
const i64 INF64 = 999999999999999999ll;

struct Train {
    struct SetBNode {
        int x, y;
        i64 dis;
        SetBNode(int x_, int y_, i64 dis_) :
            x(x_), y(y_), dis(dis_) {
        }
        inline bool operator < (const SetBNode &b) const {
            if (dis != b.dis) {
                return dis > b.dis;
            } else if (x != b.x) {
                return x < b.x;
            } else {
                return y < b.y;
            }
        }
    };
    int n;
    set<int> a[2];              //坐了人的位置
    set<SetBNode> b;            //可以坐的位置
    i64 bd[MAX_N][2];           //可以坐的每个位置的距离

    void init(int n_) {
        n = n_;
        a[0].insert(0);
        a[0].insert(n + 1);
        a[1].insert(0);
        a[1].insert(n + 1);
        b_insert(1, 0);
        memset(bd, 0, sizeof(bd));
    }

    //计算两个座位的距离平方
    inline i64 get_distance(int x1, int y1, int x2, int y2) {
        if (x2 == 0 || x2 == n + 1) {
            return INF64;
        } else {
            return 1ll * (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
        }
    }

    //计算一个空座位的最远距离，并加入到b中
    void b_insert(int x, int y) {
        // printf("b_insert x=%d,y=%d\n", x, y);
        i64 dis = INF64;
        auto it = a[0].lower_bound(x);
        dis = min(dis, get_distance(x, y, *it, 0));
        // printf("b_insert it=(%d,%d) dis=%lld\n", *it, 0, dis);
        dis = min(dis, get_distance(x, y, *--it, 0));
        // printf("b_insert it=(%d,%d) dis=%lld\n", *it, 0, dis);
        it = a[1].lower_bound(x);
        dis = min(dis, get_distance(x, y, *it, 1));
        // printf("b_insert it=(%d,%d) dis=%lld\n", *it, 1, dis);
        dis = min(dis, get_distance(x, y, *--it, 1));
        // printf("b_insert it=(%d,%d) dis=%lld\n", *it, 1, dis);
        if (bd[x][y] != dis) {
            b.erase(SetBNode(x, y, bd[x][y]));
            bd[x][y] = dis;
            b.insert(SetBNode(x, y, dis));
        }
    }
    
    inline void get_center_pos(int xl, int ysl, int xr, int ysr, int &xm, int &ym) {
        if (xl == 0) {
            xm = 1;
            ym = ysr == 1;
        } else if (xr == n + 1) {
            xm = n;
            ym = ysl == 1;
        } else {
            xm = xl + xr >> 1;
            if (xr - xl & 1) {
                if (ysl != 3) {
                    ym = ysl & 1;
                } else {
                    ym = ysr == 1;
                    xm += ysr != 3;
                }
            } else {
                ym = ysl == 1 && ysr == 1;
            }
        }
    }

    //找个座位坐下
    int enter() {
        // printf("enter\n");
        int x, y, conj = 1;
        if (1) {    //计算坐下的座位
            auto it = b.begin();
            x = it->x;
            y = it->y;
            b.erase(it);
            bd[x][y] = 0;
        }
        // printf("enter: x=%d,y=%d\n", x, y);
        a[y].insert(x);
        if (!a[!y].count(x)) {  //共轭座位空闲
            b_insert(x, !y);
            conj = 0;
        }
        if (x >= 2) {           //左边有空闲区间
            int xl0 = *-- a[0].lower_bound(x);
            int xl1 = *-- a[1].lower_bound(x);
            int xl = max(xl0, xl1);
            if (xl != x - 1) {  //左边真有
                int xm, ym;
                get_center_pos(xl, (xl0 == xl) | (xl1 == xl) << 1, x, conj ? 3 : 1 << y, xm, ym);
                b_insert(xm, ym);
            }
        }
        if (x <= n - 1) {       //右边有空闲区域
            int xr0 = *a[0].upper_bound(x);
            int xr1 = *a[1].upper_bound(x);
            int xr = min(xr0, xr1);
            if (xr != x + 1) {  //右边真有
                int xm, ym;
                get_center_pos(x, conj ? 3 : 1 << y, xr, (xr0 == xr) | (xr1 == xr) << 1, xm, ym);
                b_insert(xm, ym);
            }
        }
        return x << 1 | y;
    }

    //走了个人
    void leave(int x, int y) {
        a[y].erase(x);
        int conj = a[!y].count(x);
        //先把左右空区间的最优点删了
        if (x >= 2) {       //左边有空闲区间
            int xl0 = *-- a[0].lower_bound(x);
            int xl1 = *-- a[1].lower_bound(x);
            int xl = max(xl0, xl1);
            if (xl != x - 1) {  //左边真有
                int xm, ym;
                get_center_pos(xl, (xl0 == xl) | (xl1 == xl) << 1, x, conj ? 3 : 1 << y, xm, ym);
                b.erase(SetBNode(xm, ym, bd[xm][ym]));
                bd[xm][ym] = 0;
            }
        }
        if (x <= n - 1) {   //右边有空闲区间
            int xr0 = *a[0].upper_bound(x);
            int xr1 = *a[1].upper_bound(x);
            int xr = min(xr0, xr1);
            if (xr != x + 1) {  //右边真有
                int xm, ym;
                get_center_pos(x, conj ? 3 : 1 << y, xr, (xr0 == xr) | (xr1 == xr) << 1, xm, ym);
                b.erase(SetBNode(xm, ym, bd[xm][ym]));
                bd[xm][ym] = 0;
            }
        }
        //再把左右空区间的最优点加回去
        if (conj) {     //共轭还在
            if (x >= 2) {       //左边有空闲区间
                int xl0 = *-- a[0].lower_bound(x);
                int xl1 = *-- a[1].lower_bound(x);
                int xl = max(xl0, xl1);
                if (xl != x - 1) {  //左边真有
                    int xm, ym;
                    get_center_pos(xl, (xl0 == xl) | (xl1 == xl) << 1, x, 1 << !y, xm, ym);
                    b_insert(xm, ym);
                }
            }
            if (x <= n - 1) {   //右边有空闲区间
                int xr0 = *a[0].upper_bound(x);
                int xr1 = *a[1].upper_bound(x);
                int xr = min(xr0, xr1);
                if (xr != x + 1) {  //右边真有
                    int xm, ym;
                    get_center_pos(x, 1 << !y, xr, (xr0 == xr) | (xr1 == xr) << 1, xm, ym);
                    b_insert(xm, ym);
                }
            }
            b_insert(x, y);     //把自己加进去
        } else {        //共轭空闲
            int xl0 = *-- a[0].lower_bound(x);
            int xl1 = *-- a[1].lower_bound(x);
            int xl = max(xl0, xl1);
            int xr0 = *a[0].upper_bound(x);
            int xr1 = *a[1].upper_bound(x);
            int xr = min(xr0, xr1);
            int xm, ym;
            get_center_pos(xl, (xl0 == xl) | (xl1 == xl) << 1, xr, (xr0 == xr) | (xr1 == xr) << 1, xm, ym);
            b_insert(xm, ym);
        }
    }

    void print() const {
        printf("Train.print() {\n    ");
        for (int x = 1; x <= n; x ++) {
            printf("%d", a[0].count(x));
        }
        printf("\n    ");
        for (int x = 1; x <= n; x ++) {
            printf("%d", a[1].count(x));
        }
        printf("\n    ");
        for (auto bi: b) {
            printf("(%d,%d,d=%lld)", bi.x, bi.y, bi.dis);
        }
        printf("\n}\n");
    }
};

Train tr;
int N, M, ans[MAX_M];

int main() {
    N = read_int();
    M = read_int();
    tr.init(N);
    for (int i = 1; i <= M; i ++) {
        char op = read_char();
        while (op < 'A') {
            op = read_char();
        }
        if (op == 'E') {
            ans[i] = tr.enter();
            printf("%d %d\n", ans[i] >> 1, (ans[i] & 1) + 1);
        } else {
            int k = read_int();
            tr.leave(ans[k] >> 1, ans[k] & 1);
        }
        // tr.print();
    }
    return 0;
}