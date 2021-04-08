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
const int Bs = 500;
const int MAX_BS = Bs + 5;
const int MAX_BN = MAX_N / Bs + 5;
const int INF32 = 1e9;

inline void umin(register int &a, register int b) {
    a = a > b ? b : a;
}
inline void umax(register int &a, register int b) {
    a = a < b ? b : a;
}

int N, M, A, Bn;
int a[MAX_N];
struct BlockData {
    int L, R, vn;
    int fa[MAX_N];  //并查集
    int val[MAX_N]; //并查集根->实际数值    无=?
    int rot[MAX_N]; //实际数值->并查集根    无=0
    int vi[MAX_N];  //实际数值->块内编号    无=0
    int vx[MAX_BS]; //块内编号->实际数值    [1..vn]
    int pl[MAX_BS]; //块内编号->最左位置    [1..vn]
    int pr[MAX_BS]; //块内编号->最左位置    [1..vn]
    int vd[MAX_BS][MAX_BS]; //块内编号->最近距离    [1..vn][1..vn]

    int get_fa(register int x) {
        return fa[x] == x ? x : fa[x] = get_fa(fa[x]);
    }
    inline void clear(int k) {
        pl[k] = INF32, pr[k] = -INF32;
        for (register int j = 1, *vdk = vd[k]; j <= vn; j ++) {
            vdk[j] = INF32;
        }
        for (register int j = 1; j <= vn; j ++) {
            vd[j][k] = INF32;
        }
    }
    inline int new_id(int x) {
        vx[vi[x] = ++ vn] = x;
        return clear(vn), vn;
    }
    void build(int L_, int R_) {
        for (register int i = 1; i < MAX_N; i ++) { //初始化并查集
            fa[i] = i;
        }
        L = L_, R = R_;
        for (register int i = L, k; i <= R; i ++) { //初始化数值编号和距离
            if (!(k = vi[a[i]])) {
                val[a[i]] = rot[a[i]] = a[i];
                k = new_id(a[i]);
            }
            umin(pl[k], i), umax(pr[k], i);
            for (register int j = 1, *vdk = vd[k]; j <= vn; j ++) {
                umin(vdk[j], i - pr[j]);
            }
            for (register int j = 1, *vdk = vd[k]; j <= vn; j ++) {
                vd[j][k] = vdk[j];
            }
        }
    }
    void pushdown(int l, int r, int x, int y) {
        static int ta[MAX_N];
        for (register int i = L; i <= R; i ++) { //计算全局a[]
            ta[i] = val[get_fa(a[i])];
        }
        for (register int i = l; i <= r; i ++) {
            ta[i] = ta[i] == x ? y : ta[i];
        }
        for (register int i = L, t; i <= R; i ++) { //清空并查集
            val[get_fa(t = a[i])] = 0, fa[t] = t;
        }
        for (register int i = L, t; i <= R; i ++) { //重置并查集
            t = a[i] = ta[i];
            fa[t] = val[t] = rot[t] = t;
        }
    }
    void recollect(int x, int y) {
        static int tp[MAX_BS]; //临时存储最左/最右位置
        register int kx = vi[x], ky = vi[y];
        register int *vdx = vd[kx], *vdy = vd[ky];
        //从左往右统计
        for (register int i = 1; i <= vn; i ++) {
            tp[i] = -INF32;
        }
        for (register int i = L, k; i <= R; i ++) {
            umax(tp[k = vi[a[i]]], i);
            umin(vdx[k], i - tp[kx]);
            umin(vdy[k], i - tp[ky]);
        }
        pr[kx] = tp[kx], pr[ky] = tp[ky];
        //从右往左统计
        for (register int i = 1; i <= vn; i ++) {
            tp[i] = INF32;
        }
        for (register int i = R, k; i >= L; i --) {
            umin(tp[k = vi[a[i]]], i);
            umin(vdx[k], tp[kx] - i);
            umin(vdy[k], tp[ky] - i);
        }
        pl[kx] = tp[kx], pl[ky] = tp[ky];
        //完善信息
        for (register int j = 1; j <= vn; j ++) {
            vd[j][kx] = vdx[j];
            vd[j][ky] = vdy[j];
        }
    }
    void modify_sec(int l, int r, int x, int y) {
        int kx = vi[x];
        if (!kx || r < pl[kx] || pr[kx] < l) {  //如果[l,r]没有x
        } else if (l <= pl[kx] && pr[kx] <= r) {//如果块内x都在[l,r]内
            modify_all(x, y);
        } else {
            int flag = 0;
            for (int i = l; i <= r && !flag; i ++) {
                flag += val[get_fa(a[i])] == x;
            }
            if (flag) {    //如果[l,r]恰好没有x
                pushdown(l, r, x, y);       //将并查集信息下放到全局a[]
                vi[y] ? vi[y] : new_id(y);  //获取或新建y的编号
                clear(kx);                  //重置x的信息
                recollect(x, y);            //重新统计x,y的信息
            }
        }
    }
    void erase_id(int kx) {
        int ky = vn --;
        if (kx == ky) return;
        vx[kx] = vx[ky], vx[ky] = 0;
        vi[vx[kx]] = kx;
        pl[kx] = pl[ky], pl[ky] = 0;
        pr[kx] = pr[ky], pr[ky] = 0;
        for (register int j = 1, *vdx = vd[kx], *vdy = vd[ky]; j <= vn; j ++) {
            vdx[j] = vdy[j];
        }
        for (register int j = 1; j <= vn; j ++) {
            vd[j][kx] = vd[j][ky];
        }
        vd[kx][kx] = vd[ky][ky];
    }
    void modify_all(int x, int y) {
        if (!vi[x]) {   //如果没有x
        } else if (!vi[y]) {   //如果没有y
            val[rot[x]] = y, rot[y] = rot[x], rot[x] = 0;
            vx[vi[x]] = y, vi[y] = vi[x], vi[x] = 0;
            return;
        } else {    //x,y都有
            int kx = vi[x], ky = vi[y];
            val[rot[x]] = 0, fa[rot[x]] = rot[y], rot[x] = 0;
            vi[x] = 0, vx[kx] = 0;
            umin(pl[ky], pl[kx]), umax(pr[ky], pr[kx]);
            for (register int j = 1, *vdx = vd[kx], *vdy = vd[ky]; j <= vn; j ++) {
                umin(vdy[j], vdx[j]);
            }
            for (register int j = 1; j <= vn; j ++) {
                umin(vd[j][ky], vd[j][kx]);
            }
            erase_id(kx);
        }
    }
    void query_sec(int l, int r, int x, int y, int &prx, int &pry, int &res) {
        int kx = vi[x], ky = vi[y];
        if (!kx && !ky) return;
        for (register int i = l, t; i <= r; i ++) {
            t = val[get_fa(a[i])];
            if (t == x) umax(prx, i), umin(res, i - pry);
            if (t == y) umax(pry, i), umin(res, i - prx);
        }
    }
    void query_all(int x, int y, int &prx, int &pry, int &res) {
        int kx = vi[x], ky = vi[y];
        if (kx) umin(res, pl[kx] - pry);
        if (ky) umin(res, pl[ky] - prx);
        if (kx && ky) umin(res, vd[kx][ky]);
        if (kx) umax(prx, pr[kx]);
        if (ky) umax(pry, pr[ky]);
    }
} b[MAX_BN];

void op_modify(int l, int r, int x, int y) {
    if (x == y) return;
    int bl = (l - 2 + Bs) / Bs, br = r / Bs - 1;
    int L = bl * Bs + 1, R = min((br + 1) * Bs, N);
    if (bl > br + 1) {
        b[bl - 1].modify_sec(l, r, x, y);
    } else {
        if (l < L) b[bl - 1].modify_sec(l, L - 1, x, y);
        for (int i = bl; i <= br; i ++) b[i].modify_all(x, y);
        if (R < r) b[br + 1].modify_sec(R + 1, r, x, y);
    }
}
int op_query(int l, int r, int x, int y) {
    int bl = (l - 2 + Bs) / Bs, br = r / Bs - 1;
    int L = bl * Bs + 1, R = min((br + 1) * Bs, N);
    int prx = -INF32, pry = -INF32, res = INF32;
    if (bl > br + 1) {
        b[bl - 1].query_sec(l, r, x, y, prx, pry, res);
    } else {
        if (l < L) b[bl - 1].query_sec(l, L - 1, x, y, prx, pry, res);
        for (int i = bl; i <= br; i ++) b[i].query_all(x, y, prx, pry, res);
        if (R < r) b[br + 1].query_sec(R + 1, r, x, y, prx, pry, res);
    }
    return res == INF32 ? -1 : res;
}

int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
        A = max(A, a[i]);
    }
    Bn = (N - 1) / Bs + 1;
    for (int i = 0; i < Bn; i ++) {
        b[i].build(i * Bs + 1, min((i + 1) * Bs, N));
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        int l = read_int(), r = read_int();
        int x = read_int(), y = read_int();
        if (op == 1) {
            A = max(A, y);
            op_modify(l, r, x, y);
        } else {
            int res = op_query(l, r, x, y);
            printf("%d\n", res);
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}