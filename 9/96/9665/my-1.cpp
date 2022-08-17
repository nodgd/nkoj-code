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

typedef long long i64;
const int MAX_N = 100000 + 5;
const int MAX_Q = 200000 + 15;
const int MAX_SEG = 1 << 19 | 5;

struct Point {
    int x, y;
    Point() : x(0), y(0) {}
    Point(int x_, int y_) : x(x_), y(y_) {}
    int half() const {
        return y > 0 || y == 0 && x < 0;
    }
};
bool operator == (const Point &a, const Point &b) {
    return a.x == b.x && a.y == b.y;
}
bool operator < (const Point &a, const Point &b) {
    return a.x < b.x || a.x == b.x && a.y < b.y;
}
Point operator + (const Point &a, const Point &b) {
    return Point(a.x + b.x, a.y + b.y);
}
Point operator - (const Point &a, const Point &b) {
    return Point(a.x - b.x, a.y - b.y);
}
i64 operator * (const Point &a, const Point &b) {
    return 1ll * a.x * b.y - 1ll * a.y * b.x;
}
i64 operator % (const Point &a, const Point &b) {
    return 1ll * a.x * b.x + 1ll * a.y * b.y;
}

struct Query {
    Point p;
    int i;
};
bool operator < (const Query &a, const Query &b) {
    int ap = a.p.half(), bp = b.p.half();
    if (ap != bp) return ap < bp;
    return a.p * b.p > 0;
}

int N, Q, Q0;
Point a[MAX_N];
i64 cross(int i, int j, int k) {
    return (a[j] - a[i]) * (a[k] - a[i]);
}

Query q[MAX_Q];
i64 qans[MAX_Q];
vector<int> seg[MAX_SEG];

struct StackNode {
    int ty, op, i, j;
    StackNode() {}
    StackNode(int ty_, int op_, int i_, int j_)
        : ty(ty_), op(op_), i(i_), j(j_) {
    }
};
stack<StackNode> st;

mt19937 Rand(12345);
struct TreapNode {
    int ls, rs, up;
    int lid, rid;
    i64 sum;
    void clear() {
        ls = rs = lid = rid = 0, sum = 0;
    }
};
struct Treap {
    int root, ty;
    TreapNode node[MAX_N << 1];
    
    void update(int i) {
        node[i].sum = node[node[i].ls].sum + node[node[i].rs].sum;
        if (node[i].rid) node[i].sum += a[i] * a[node[i].rid];
    }
    void update_all(int i, int k) {
        if (i == k) {
            update(i);
            return;
        }
        if (a[k] < a[i]) {
            update_all(node[i].ls, k);
        } else {
            update_all(node[i].rs, k);
        }
        update(i);
    }
    void __split(int i, int k, int &jl, int &jr) {
        if (!i) {
            jl = jr = 0;
            return;
        }
        if (a[k] < a[i]) {
            jr = i;
            __split(node[i].ls, k, jl, node[i].ls);
        } else {
            jl = i;
            __split(node[i].rs, k, node[i].rs, jr);
        }
        update(i);
    }
    void split(int i, int k, int &jl, int &jr) {
        if (!k) {
            jl = 0, jr = i;
        } else if (!node[k].rid) {
            jl = k, jr = 0;
        } else {
            int k_ = node[k].rid;
            node[k_].lid = 0;
            node[k].rid = 0;
            update_all(i, k);
            update_all(i, k_);
            __split(i, k, jl, jr);
        }
    }

    int get_back(int i) {
        for (; node[i].rs; i = node[i].rs);
        return i;
    }
    int get_front(int i) {
        for (; node[i].ls; i = node[i].ls);
        return i;
    }
    int __merge(int i, int j) {
        if (!i || !j) return i | j;
        if (node[i].up < node[j].up) {
            node[i].rs = __merge(node[i].rs, j);
            update(i);
            return i;
        } else {
            node[j].ls = __merge(i, node[j].ls);
            update(j);
            return j;
        }
    }
    int merge(int i, int j) {
        if (!i || !j) return i | j;
        int ii = get_back(i);
        int jj = get_front(j);
        node[ii].rid = jj;
        node[jj].lid = ii;
        update_all(i, ii);
        update_all(j, jj);
        return __merge(i, j);
    }

    int query_left(int i, int k) {
        while (i) {
            if (a[k] < a[i]) {
                i = node[i].ls;
            } else if (node[i].rid && a[node[i].rid] < a[k] && ty * cross(i, node[i].rid, k) < 0) {
                i = node[i].rs;
            } else if (node[i].lid && ty * cross(node[i].lid, i, k) >= 0) {
                i = node[i].ls;
            } else {
                return i;
            }
        }
        return 0;
    }
    int query_right(int i, int k) {
        while (i) {
            if (a[i] < a[k]) {
                i = node[i].rs;
            } else if (node[i].lid && a[k] < a[node[i].lid] && ty * cross(k, node[i].lid, i) < 0) {
                i = node[i].ls;
            } else if (node[i].rid && ty * cross(i, node[i].rid, k) >= 0) {
                i = node[i].rs;
            } else {
                return i;
            }
        }
        return 0;
    }
    void push(int k) {
        // printf("push: ty=%d,k=%d\n", ty, k);
        // print();
        // fflush(stdout);
        node[k].clear();
        int il = query_left(root, k);
        int ir = query_right(root, k);
        // printf("    il=%d,ir=%d\n", il, ir);
        // fflush(stdout);
        if (!il || !ir || ty * cross(il, k, ir) < 0) {
            int rt1 = 0, rt2 = 0;
            st.push((StackNode){ty, 3, root, 0});

            if (ir && node[ir].lid) {
                split(root, node[ir].lid, root, rt2);
                st.push((StackNode){ty, 1, root, rt2});
            } else if (ir) {
                rt2 = root, root = 0;
            }
            // printf("    split[1]  root=%d, rt2=%d\n", root, rt2);
            // if (root) print(root);
            // if (rt2) print(rt2);


            if (il && node[il].rid) {
                split(root, il, root, rt1);
                st.push((StackNode){ty, 1, root, rt1});
            } else if (!il) {
                rt1 = root, root = 0;
            }
            // printf("    split[2]  root=%d, rt1=%d\n", root, rt1);
            // if (root) print(root);
            // if (rt1) print(rt1);


            // printf("    merge[3]  root=%d, k=%d\n", root, k);
            if (root) {
                root = merge(root, k);
                st.push((StackNode){ty, 2, root, il});
            } else {
                update(root = k);
            }
            // printf("    merge[3]  root=%d\n", root);
            // if (root) print(root);

            // printf("    merge[4]  root=%d, rt2=%d\n", root, rt2);
            if (rt2) {
                root = merge(root, rt2);
                st.push((StackNode){ty, 2, root, k});
            }
            // printf("    merge[4]  root=%d\n", root);
            // if (root) print(root);

        }
        // print();
    }
    void back(const StackNode &t) {
        // printf("back: ty=%d\n", ty);
        // fflush(stdout);
        if (t.op == 1) {
            merge(t.i, t.j);
        } else if (t.op == 2) {
            int jl, jr;
            split(t.i, t.j, jl, jr);
        } else {
            root = t.i;
        }
    }

    // void __print(int i) {
    //     if (!i) return;
    //     __print(node[i].ls);
    //     printf("%d,", i);
    //     __print(node[i].rs);
    // }
    // void print(int i = -1) {
    //     if (i == -1) i = root;
    //     printf("----print: ty=%d,    treap=", ty);
    //     __print(i);
    //     printf("    list=");
    //     for (int j = get_front(i); j; j = node[j].rid) {
    //         printf("%d,", j);
    //     }
    //     printf("\n");
    //     fflush(stdout);
    // }
} cu, cd;
void treap_init() {
    cu.ty = 1, cd.ty = -1;
    for (int i = 1; i <= N; i ++) {
        cu.node[i].up = Rand();
        cd.node[i].up = Rand();
    }
}

void segment_insert(int i, int l, int r, int ml, int mr, int mk) {
    if (ml <= l && r <= mr) return seg[i].push_back(mk);
    int mid = l + r >> 1;
    if (ml <= mid) segment_insert(i << 1, l, mid, ml, mr, mk);
    if (mid < mr) segment_insert(i << 1 | 1, mid + 1, r, ml, mr, mk);
}
void segment_solve(int i, int l, int r) {
    // printf("segment_solve: i=%d, l=%d,r=%d,  seg=", i, l, r);
    // for (int k: seg[i]) {
    //     printf("%d,", k);
    // }
    // printf("\n");
    // fflush(stdout);
    
    int sz = st.size(), mid = l + r >> 1;
    for (int k: seg[i]) {
        cu.push(k), cd.push(k);
        // printf("\n\n");
    }
    // printf("segment_solve: i=%d,l=%d,r=%d\n", i, l, r);
    // fflush(stdout);
    if (l == r) {
        i64 su = cu.root ? cu.node[cu.root].sum : 0;
        i64 sd = cd.root ? cd.node[cd.root].sum : 0;
        qans[q[l].i] = sd - su;
        // printf("segment_solve: qans[%d]= %lld - %lld = %lld\n", l, sd, su, sd - su);
    } else {
        segment_solve(i << 1, l, mid);
        segment_solve(i << 1 | 1, mid + 1, r);
    }
    for (StackNode t; st.size() > sz; st.pop()) {
        t = st.top();
        (t.ty == 1 ? cu : cd).back(t);
    }
    // printf("segment_solve: i=%d, l=%d,r=%d,  back\n", i, l, r);
    // cu.print();
    // cd.print();
    // fflush(stdout);
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i].x = read_int(), a[i].y = read_int();
    }
    sort(a + 1, a + 1 + N);
    if (1) {
        int n = 0;
        for (int i = 1; i <= N; i ++) {
            if (a[i].x == 0 && a[i].y == 0) continue;
            if (n && a[i].x == a[n].x && a[i].y == a[n].y) continue;
            a[++ n] = a[i];
        }
        N = n;
    }

    for (int i = 1; i <= Q; i ++) {
        int x = read_int(), y = read_int();
        q[i].p = Point(x, y);
        q[i].i = i;
    }
    // if (1) {
    //     Q ++, q[Q].i = Q, q[Q].p = Point(1, 0);
    //     Q ++, q[Q].i = Q, q[Q].p = Point(-1, 0);
    //     Q ++, q[Q].i = Q, q[Q].p = Point(0, 1);
    //     Q ++, q[Q].i = Q, q[Q].p = Point(0, -1);
    // }

    sort(q + 1, q + 1 + Q);
    // for (int i = 1; i <= Q; i ++) {
    //     printf("q[%d]=(%d,%d)%d\n", i, q[i].p.x, q[i].p.y, q[i].p.half());
    // }
    for (int i = 1; i <= N; i ++) {
        q[0].p = Point(a[i].y, -a[i].x);
        int l = upper_bound(q + 1, q + 1 + Q, q[0]) - q;
        // upper_bound(qt + 1, qt + 1 + Q, tl <= -PI ? tl + PI * 2 : tl) - qt;
        q[0].p = Point(-a[i].y, a[i].x);
        int r = lower_bound(q + 1, q + 1 + Q, q[0]) - q - 1;
        // lower_bound(qt + 1, qt + 1 + Q, tr > PI ? tr - PI * 2 : tr) - qt - 1;
        // printf("a[%d]=(%d,%d)  l=%d,r=%d\n", i, a[i].x, a[i].y, l, r);
        if (l > Q && r < 1) continue;
        if (l > Q) l = 1;
        if (r < 1) r = Q;
        if (a[i] % q[l].p <= 0) continue;
        // printf("a[%d]=(%d,%d)  l=%d,r=%d\n", i, a[i].x, a[i].y, l, r);
        if (l <= r) {
            segment_insert(1, 1, Q, l, r, i);
        } else {
            segment_insert(1, 1, Q, 1, r, i);
            segment_insert(1, 1, Q, l, Q, i);
        }
    }
    // fflush(stdout);

    treap_init();
    segment_solve(1, 1, Q);
    for (int i = 1; i <= Q; i ++) {
        printf("%lld\n", qans[i]);
    }
    return 0;
}