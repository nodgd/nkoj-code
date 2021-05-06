#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

int N, fac[7];
vector<int*> gs[5040];
struct Point {
    int x, y;
    Point() {}
    Point(int x_, int y_) : x(x_), y(y_) {}
};

void dfs_compact(Point p[], int n, int xl, int xr, int yl, int yr, int f[], vector<int*> &g) {
    auto mdf_f = [&] (int l, int r, int t) {    //修改f数组
        for (int i = l; i < r; i ++) f[i] += t;
    };
    auto new_f = [&] () {   //向g中添加新的f数组
        int *f_ = new int[12];
        for (int i = 0; i < 12; i ++) f_[i] = f[i];
        g.push_back(f_);
    };
    auto get_p = [&] (int x, int y) {   //查找一个点是否存在
        for (int i = 0; i < n; i ++) if (p[i].x == x && p[i].y == y) return 1;
        return 0;
    };

    //一列,一行
    if (xl == xr) return mdf_f(6 + yl, 6 + yr, +1), new_f(), mdf_f(6 + yl, 6 + yr, -1);
    if (yl == yr) return mdf_f(xl, xr, +1), new_f(), mdf_f(xl, xr, -1);

    //压缩一个边界并递归
    Point q[7];
    auto compact_xl = [&] () {
        int m = 0, c = n;
        for (int i = 0; i < n; i ++) {
            if (p[i].x != xl) {
                q[m ++] = p[i], c --;
            } else if (!get_p(p[i].x + 1, p[i].y)) {
                q[m ++] = Point(p[i].x + 1, p[i].y);
            }
        }
        f[xl] += c;
        dfs_compact(q, m, xl + 1, xr, yl, yr, f, g);
        f[xl] -= c;
    };
    auto compact_xr = [&] () {
        int m = 0, c = n;
        for (int i = 0; i < n; i ++) {
            if (p[i].x != xr) {
                q[m ++] = p[i], c --;
            } else if (!get_p(p[i].x - 1, p[i].y)) {
                q[m ++] = Point(p[i].x - 1, p[i].y);
            }
        }
        f[xr - 1] += c;
        dfs_compact(q, m, xl, xr - 1, yl, yr, f, g);
        f[xr - 1] -= c;
    };
    auto compact_yl = [&] () {
        int m = 0, c = n;
        for (int i = 0; i < n; i ++) {
            if (p[i].y != yl) {
                q[m ++] = p[i], c --;
            } else if (!get_p(p[i].x, p[i].y + 1)) {
                q[m ++] = Point(p[i].x, p[i].y + 1);
            }
        }
        f[6 + yl] += c;
        dfs_compact(q, m, xl, xr, yl + 1, yr, f, g);
        f[6 + yl] -= c;
    };
    auto compact_yr = [&] () {
        int m = 0, c = n;
        for (int i = 0; i < n; i ++) {
            if (p[i].y != yr) {
                q[m ++] = p[i], c --;
            } else if (!get_p(p[i].x, p[i].y - 1)) {
                q[m ++] = Point(p[i].x, p[i].y - 1);
            }
        }
        f[6 + yr - 1] += c;
        dfs_compact(q, m, xl, xr, yl, yr - 1, f, g);
        f[6 + yr - 1] -= c;
    };

    //统计每个边界的点数
    int cxl = 0, cxr = 0, cyl = 0, cyr = 0;
    for (int i = 0; i < n; i ++) cxl += p[i].x == xl, cxr += p[i].x == xr, cyl += p[i].y == yl, cyr += p[i].y == yr;
    //某个边界只有一个点
    if (cxl == 1) return compact_xl();
    if (cxr == 1) return compact_xr();
    if (cyl == 1) return compact_yl();
    if (cyr == 1) return compact_yr();
    //某个角有一个点，且相邻两条边各有另外一个点
    if (cxl == 2 && cyl == 2 && get_p(xl, yl)) return compact_xl(), compact_yl();
    if (cxl == 2 && cyr == 2 && get_p(xl, yr)) return compact_xl(), compact_yr();
    if (cxr == 2 && cyl == 2 && get_p(xr, yl)) return compact_xr(), compact_yl();
    if (cxr == 2 && cyr == 2 && get_p(xr, yr)) return compact_xr(), compact_yr();

    int b[9];   //位置到点的映射
    auto get_n7pd = [&] (int x, int y) {    //点的位置编号
        return (x == xr ? 6 : x != xl ? 3 : 0) + (y == yr ? 2 : y != yl ? 1 : 0);
    };
    auto check_n7pd = [&] () {  //检查是否是n=7且都在边界的情况
        if (!(n == 7 && xl + 2 <= xr && yl + 2 <= yr)) return false;
        int c = 0;
        for (int i = 0; i < 9; i ++) b[i] = -1;
        for (int i = 0; i < n; i ++) b[get_n7pd(p[i].x, p[i].y)] = i;
        for (int i = 0; i < 9; i ++) c += i != 4 && b[i] >= 0;
        return c == 7;
    };
    //n=7且都在边界，枚举环上生成树
    if (check_n7pd()) {
        int x3 = p[b[3]].x, x5 = p[b[5]].x, y1 = p[b[1]].y, y7 = p[b[7]].y;
        for (int i = 0; i < 9; i ++) b[i] = b[i] >= 0;
        mdf_f(xl, xr, +2), mdf_f(6 + yl, 6 + yr, +2);
        //缺的角,缺的边
        if (!b[0]) mdf_f(xl, x3, -1), mdf_f(6 + yl, 6 + y1, -1), new_f(), mdf_f(xl, x3, +1), mdf_f(6 + yl, 6 + y1, +1);
        if (!b[2]) mdf_f(xl, x5, -1), mdf_f(6 + y1, 6 + yr, -1), new_f(), mdf_f(xl, x5, +1), mdf_f(6 + y1, 6 + yr, +1);
        if (!b[6]) mdf_f(x3, xr, -1), mdf_f(6 + yl, 6 + y7, -1), new_f(), mdf_f(x3, xr, +1), mdf_f(6 + yl, 6 + y7, +1);
        if (!b[8]) mdf_f(x5, xr, -1), mdf_f(6 + y7, 6 + yr, -1), new_f(), mdf_f(x5, xr, +1), mdf_f(6 + y7, 6 + yr, +1);
        if (!b[1] || !b[7]) mdf_f(6 + yl, 6 + yr, -1), new_f(), mdf_f(6 + yl, 6 + yr, +1);
        if (!b[3] || !b[5]) mdf_f(xl, xr, -1), new_f(), mdf_f(xl, xr, +1);
        //不缺的边
        if (b[1]) mdf_f(6 + yl, 6 + y1, -1), new_f(), mdf_f(6 + yl, 6 + y1, +1);
        if (b[1]) mdf_f(6 + y1, 6 + yr, -1), new_f(), mdf_f(6 + y1, 6 + yr, +1);
        if (b[7]) mdf_f(6 + yl, 6 + y7, -1), new_f(), mdf_f(6 + yl, 6 + y7, +1);
        if (b[7]) mdf_f(6 + y7, 6 + yr, -1), new_f(), mdf_f(6 + y7, 6 + yr, +1);
        if (b[3]) mdf_f(xl, x3, -1), new_f(), mdf_f(xl, x3, +1);
        if (b[3]) mdf_f(x3, xr, -1), new_f(), mdf_f(x3, xr, +1);
        if (b[5]) mdf_f(xl, x5, -1), new_f(), mdf_f(xl, x5, +1);
        if (b[5]) mdf_f(x5, xr, -1), new_f(), mdf_f(x5, xr, +1);
        mdf_f(xl, xr, -2), mdf_f(6 + yl, 6 + yr, -2);
        return;
    }
    //其他情况递归四个分支
    compact_xl(), compact_xr(), compact_yl(), compact_yr();
}
void reduce_gs(vector<int*> &g) {   //去掉不优和冗余的状态
    auto cmp_f = [] (int* f0, int* f1) {
        int t0 = 0, t1 = 0;
        for (int i = 0; i < 12; i ++) t0 += f0[i] < f1[i], t1 += f0[i] > f1[i];
        return t0 ? t1 ? 2 : -1 : t1 ? 1 : 0;
    };
    vector<int*> gg;
    for (int i = 0; i < (int)g.size(); i ++) {
        for (int j = 0; j < (int)gg.size(); j ++) {
            int t = cmp_f(g[i], gg[j]);
            if (t == -1) {
                delete[] gg[j];
                gg[j] = gg.back();
                gg.pop_back();
                j --;
            } else if (t == 1 || t == 0) {
                delete[] g[i];
                g[i] = NULL;
                break;
            }
        }
        if (g[i]) gg.push_back(g[i]);
    }
    g = gg;
}
void init_all() {
    static int a[7], f[12];
    static Point p[7];
    for (int i = fac[0] = 1; i < N; i ++) fac[i] = fac[i - 1] * i;
    for (int i = 0; i < N; i ++) a[i] = p[i].x = i;
    for (int rk = 0; ; rk ++) {
        for (int i = 0; i < N; i ++) p[i].y = a[i];
        dfs_compact(p, N, 0, N - 1, 0, N - 1, f, gs[rk]);
        reduce_gs(gs[rk]);
        if (!next_permutation(a, a + N)) break;
    }
}

int T, A, C, Mx, My, Sx, Sy;
char Ty[5];
void solve_one() {
    Point p[7];
    int rk = 0, ans = 1e9, s, fv[12] = {};
    for (int i = 0; i < N; i ++) {
        p[i].x = Sx % Mx, p[i].y = Sy % My;
        if (Ty[0] == 'B' && i < 3) {
            p[i].x += Mx, p[i].y += My;
        }
        Sx = 1ll * Sx * A + C >> 16 & 0xffff;
        Sy = 1ll * Sy * A + C >> 16 & 0xffff;
    }
    sort(p, p + N, [] (Point &a, Point &b) { return a.y < b.y; });
    for (int i = 0; i + 1 < N; i ++) fv[6 + i] = p[i + 1].y - p[i].y;
    for (int i = 0; i < N; i ++) p[i].y = i;
    sort(p, p + N, [] (Point &a, Point &b) { return a.x < b.x; });
    for (int i = 0; i + 1 < N; i ++) fv[i] = p[i + 1].x - p[i].x;
    for (int i = 0; i < N; i ++) p[i].x = i;
    for (int i = 0, c = 0; i < N; i ++, c = 0) {
        for (int j = i + 1; j < N; j ++) c += p[i].y > p[j].y;
        rk += c * fac[N - i - 1];
    }
    for (int* f: gs[rk]) {
        for (int j = s = 0; j < 12; j ++) s += f[j] * fv[j];
        ans = ans > s ? s : ans;
    }
    write_int(ans), write_char('\n');
}
int main() {
    scanf("%d%d", &T, &N);
    init_all();
    scanf("%d%d%d%d%d%d%s", &A, &C, &Mx, &My, &Sx, &Sy, Ty);
    for (int i = 0; i < T; i ++) solve_one();
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}