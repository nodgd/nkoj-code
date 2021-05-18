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

const int MAX_N = 7 + 5;
const int MAX_FAC = 5040 + 5;

int N, fac[MAX_N];
vector<int*> gs[MAX_FAC];

struct Point {
    int x, y;
    Point() {}
    Point(int x_, int y_) : x(x_), y(y_) {}
};

namespace Init {
    inline int swap(Point &a, Point &b) {
        return ::swap(a, b), 0;
    }

    Point p[MAX_N];
    int rk, a[MAX_N], f[14];

    inline int* newf() {
        // printf("        newf: ");
        // for (int i = 0; i < 14; i ++) printf("%d,", f[i]);
        // printf("\n\n");
        int *g = new int[14];
        for (int i = 0; i < 14; i ++) g[i] = f[i];
        return g;
    }
    void dfs_compact(int n, int xl, int xr, int yl, int yr) {
        // printf("dfs: n=%d, x=[%d,%d],y=[%d,%d]\n", n, xl, xr, yl, yr);
        // printf("    ");
        // for (int i = 0; i < n; i ++) {
        //     printf("(%d,%d) ", p[i].x, p[i].y);
        // }
        // printf("\n");
        // printf("    f=");
        // for (int i = 0; i < 14; i ++) printf("%d,", f[i]);
        // printf("\n\n");

        //直接返回的情况
        if (xl == xr) { // 排成一列
            for (int y = yl; y < yr; y ++) f[N + y] ++;
            gs[rk].push_back(newf());
            for (int y = yl; y < yr; y ++) f[N + y] --;
            return;
        }
        if (yl == yr) {  // 排成一行
            for (int x = xl; x < xr; x ++) f[x] ++;
            gs[rk].push_back(newf());
            for (int x = xl; x < xr; x ++) f[x] --;
            return;
        }
        if (xl + 1 == xr && yl + 1 == yr) {  // 形成2*2网格
            f[xl] ++, f[N + yl] += 2;
            gs[rk].push_back(newf());
            f[xl] ++, f[N + yl] --;
            gs[rk].push_back(newf());
            f[xl] -= 2, f[N + yl] --;
            return;
        } 

        int cxl = 0, cxr = 0, cyl = 0, cyr = 0, j, jj, k, kk;
        auto get_id_by_x = [&] (int x) {
            for (int i = 0; i < n; i ++) if (p[i].x == x) return i;
            return -1;
        };
        auto get_id_by_y = [&] (int y) {
            for (int i = 0; i < n; i ++) if (p[i].y == y) return i;
            return -1;
        };
        auto get_id_by_xy = [&] (int x, int y) {
            for (int i = 0; i < n; i ++) if (p[i].x == x && p[i].y == y) return i;
            return -1;
        };

        //递归一个分支的情况
        for (int i = 0; i < n; i ++) cxl += p[i].x == xl;
        if (cxl == 1) { //左边只有一个点
            f[xl] ++;
            j = get_id_by_x(xl);
            jj = get_id_by_xy(p[j].x + 1, p[j].y);
            jj == -1 ? p[j].x ++ : swap(p[j], p[-- n]);
            dfs_compact(n, xl + 1, xr, yl, yr);
            jj == -1 ? p[j].x -- : swap(p[j], p[n ++]);
            f[xl] --;
            return;
        }
        for (int i = 0; i < n; i ++) cxr += p[i].x == xr;
        if (cxr == 1) { //右边只有一个点
            f[xr - 1] ++;
            j = get_id_by_x(xr);
            jj = get_id_by_xy(p[j].x - 1, p[j].y);
            jj == -1 ? p[j].x -- : swap(p[j], p[-- n]);
            dfs_compact(n, xl, xr - 1, yl, yr);
            jj == -1 ? p[j].x ++ : swap(p[j], p[n ++]);
            f[xr - 1] --;
            return;
        }
        for (int i = 0; i < n; i ++) cyl += p[i].y == yl;
        if (cyl == 1) { //下边只有一个点
            f[N + yl] ++;
            j = get_id_by_y(yl);
            jj = get_id_by_xy(p[j].x, p[j].y + 1);
            jj == -1 ? p[j].y ++ : swap(p[j], p[-- n]);
            dfs_compact(n, xl, xr, yl + 1, yr);
            jj == -1 ? p[j].y -- : swap(p[j], p[n ++]);
            f[N + yl] --;
            return;
        }
        for (int i = 0; i < n; i ++) cyr += p[i].y == yr;
        if (cyr == 1) { //上边只有一个点
            f[N + yr - 1] ++;
            j = get_id_by_y(yr);
            jj = get_id_by_xy(p[j].x, p[j].y - 1);
            jj == -1 ? p[j].y -- : swap(p[j], p[-- n]);
            dfs_compact(n, xl, xr, yl, yr - 1);
            jj == -1 ? p[j].y ++ : swap(p[j], p[n ++]);
            f[N + yr - 1] --;
            return;
        }
        
        //递归两个分支的情况
        auto compact2_xl = [&] () { //简化左边两个点
            f[xl] += 2;
            jj = get_id_by_xy(p[j].x + 1, p[j].y);
            jj == -1 ? p[j].x ++ : swap(p[j], p[-- n]);
            // printf(":: compact2_xl j=%d,jj=%d\n", j, jj);
            k = get_id_by_x(xl);
            kk = get_id_by_xy(p[k].x + 1, p[k].y);
            // printf(":: compact2_xl k=%d,kk=%d\n", k, kk);
            kk == -1 ? p[k].x ++ : swap(p[k], p[-- n]);
            dfs_compact(n, xl + 1, xr, yl, yr);
            kk == -1 ? p[k].x -- : swap(p[k], p[n ++]);
            jj == -1 ? p[j].x -- : swap(p[j], p[n ++]);
            f[xl] -= 2;
        };
        auto compact2_xr = [&] () { //简化右边两个点
            f[xr - 1] += 2;
            jj = get_id_by_xy(p[j].x - 1, p[j].y);
            jj == -1 ? p[j].x -- : swap(p[j], p[-- n]);
            k = get_id_by_x(xr);
            kk = get_id_by_xy(p[k].x - 1, p[k].y);
            kk == -1 ? p[k].x -- : swap(p[k], p[-- n]);
            dfs_compact(n, xl, xr - 1, yl, yr);
            kk == -1 ? p[k].x ++ : swap(p[k], p[n ++]);
            jj == -1 ? p[j].x ++ : swap(p[j], p[n ++]);
            f[xr - 1] -= 2;
        };
        auto compact2_yl = [&] () { //简化下边两个点
            f[N + yl] += 2;
            jj = get_id_by_xy(p[j].x, p[j].y + 1);
            jj == -1 ? p[j].y ++ : swap(p[j], p[-- n]);
            // printf(":: compact2_yl j=%d,jj=%d\n", j, jj);
            k = get_id_by_y(yl);
            kk = get_id_by_xy(p[k].x, p[k].y + 1);
            // printf(":: compact2_yl k=%d,kk=%d\n", k, kk);
            kk == -1 ? p[k].y ++ : swap(p[k], p[-- n]);
            dfs_compact(n, xl, xr, yl + 1, yr);
            kk == -1 ? p[k].y -- : swap(p[k], p[n ++]);
            jj == -1 ? p[j].y -- : swap(p[j], p[n ++]);
            f[N + yl] -= 2;
        };
        auto compact2_yr = [&] () { //简化上边两个点
            f[N + yr - 1] += 2;
            jj = get_id_by_xy(p[j].x, p[j].y - 1);
            jj == -1 ? p[j].y -- : swap(p[j], p[-- n]);
            k = get_id_by_y(yr);
            kk = get_id_by_xy(p[k].x, p[k].y - 1);
            kk == -1 ? p[k].y -- : swap(p[k], p[-- n]);
            dfs_compact(n, xl, xr, yl, yr - 1);
            kk == -1 ? p[k].y ++ : swap(p[k], p[n ++]);
            jj == -1 ? p[j].y ++ : swap(p[j], p[n ++]);
            f[N + yr - 1] -= 2;
        };

        // printf("    c=%d,%d,%d,%d\n", cxl, cxr, cyl, cyr);
        if (cxl == 2 && cyl == 2 && (j = get_id_by_xy(xl, yl)) != -1) {
            // printf("    xl=%d,yl=%d: j=%d\n", xl, yl, j);
            compact2_xl(); compact2_yl(); return;
        }
        if (cxl == 2 && cyr == 2 && (j = get_id_by_xy(xl, yr)) != -1) {
            compact2_xl(); compact2_yr(); return;
        }
        if (cxr == 2 && cyl == 2 && (j = get_id_by_xy(xr, yl)) != -1) {
            compact2_xr(); compact2_yl(); return;
        }
        if (cxr == 2 && cyr == 2 && (j = get_id_by_xy(xr, yr)) != -1) {
            compact2_xr(); compact2_yr(); return;
        }

        if (n == 7 && xl + 2 <= xr && yl + 2 <= yr) {   //n=7的补充
            auto get_pd = [&] (int x, int y) {
                return (x == xr ? 6 : x != xl ? 3 : 0) + (y == yr ? 2 : y != yl ? 1 : 0);
            };
            auto modify_f = [] (int l, int r, int t) {
                for (int i = l; i < r; i ++) f[i] += t;
            };
            int b[9], bc = 0;
            for (int i = 0; i < 9; i ++) b[i] = -1;
            for (int i = 0; i < n; i ++) b[get_pd(p[i].x, p[i].y)] = i;
            for (int i = 0; i < 9; i ++) bc += i != 4 && b[i] >= 0;

            // printf("    circle7? b=%d,%d,%d,%d,%d,%d,%d,%d,%d, bc=%d\n", 
            //     b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7], b[8], bc
            // );

            if (bc == 7) {
                //全都在边界上，枚举环上生成树
                int x3 = p[b[3]].x, x5 = p[b[5]].x, y1 = p[b[1]].y, y7 = p[b[7]].y;

                // printf("    circle7!  x3=%d,x5=%d,y1=%d,y7=%d\n", x3, x5, y1, y7);

                modify_f(xl, xr, +2), modify_f(N + yl, N + yr, +2);

                //考虑缺损位置
                if (b[0] == -1) {
                    modify_f(xl, x3, -1), modify_f(N + yl, N + y1, -1);
                    gs[rk].push_back(newf());
                    modify_f(xl, x3, +1), modify_f(N + yl, N + y1, +1);
                }
                if (b[2] == -1) {
                    modify_f(xl, x5, -1), modify_f(N + y1, N + yr, -1);
                    gs[rk].push_back(newf());
                    modify_f(xl, x5, +1), modify_f(N + y1, N + yr, +1);
                }
                if (b[6] == -1) {
                    modify_f(x3, xr, -1), modify_f(N + yl, N + y7, -1);
                    gs[rk].push_back(newf());
                    modify_f(x3, xr, +1), modify_f(N + yl, N + y7, +1);
                }
                if (b[8] == -1) {
                    modify_f(x5, xr, -1), modify_f(N + y7, N + yr, -1);
                    gs[rk].push_back(newf());
                    modify_f(x5, xr, +1), modify_f(N + y7, N + yr, +1);
                }
                if (b[1] == -1 || b[7] == -1) {
                    modify_f(N + yl, N + yr, -1);
                    gs[rk].push_back(newf());
                    modify_f(N + yl, N + yr, +1);
                }
                if (b[3] == -1 || b[5] == -1) {
                    modify_f(xl, xr, -1);
                    gs[rk].push_back(newf());
                    modify_f(xl, xr, +1);
                }
                //非缺损位置
                if (b[0] != -1 && b[1] != -1 && b[7] != -1) {
                    modify_f(N + yl, N + y1, -1);
                    gs[rk].push_back(newf());
                    modify_f(N + yl, N + y1, +1);
                }
                if (b[1] != -1 && b[2] != -1 && b[7] != -1) {
                    modify_f(N + y1, N + yr, -1);
                    gs[rk].push_back(newf());
                    modify_f(N + y1, N + yr, +1);
                }
                if (b[6] != -1 && b[7] != -1 && b[1] != -1) {
                    modify_f(N + yl, N + y7, -1);
                    gs[rk].push_back(newf());
                    modify_f(N + yl, N + y7, +1);
                }
                if (b[7] != -1 && b[8] != -1 && b[1] != -1) {
                    modify_f(N + y7, N + yr, -1);
                    gs[rk].push_back(newf());
                    modify_f(N + y7, N + yr, +1);
                }
                if (b[0] != -1 && b[3] != -1 && b[5] != -1) {
                    modify_f(xl, x3, -1);
                    gs[rk].push_back(newf());
                    modify_f(xl, x3, +1);
                }
                if (b[3] != -1 && b[6] != -1 && b[5] != -1) {
                    modify_f(x3, xr, -1);
                    gs[rk].push_back(newf());
                    modify_f(x3, xr, +1);
                }
                if (b[2] != -1 && b[5] != -1 && b[3] != -1) {
                    modify_f(xl, x5, -1);
                    gs[rk].push_back(newf());
                    modify_f(xl, x5, +1);
                }
                if (b[5] != -1 && b[8] != -1 && b[3] != -1) {
                    modify_f(x5, xr, -1);
                    gs[rk].push_back(newf());
                    modify_f(x5, xr, +1);
                }
                modify_f(xl, xr, -2), modify_f(N + yl, N + yr, -2);
                //return;
            }
        }
        //递归四个分支
        if (1) {
            Point q[MAX_N];
            int n_ = n, c;
            for (int i = 0; i < n; i ++) q[i] = p[i];
            //左边
            for (c = 0; (j = get_id_by_x(xl)) != -1; c ++) {
                jj = get_id_by_xy(p[j].x + 1, p[j].y);
                jj == -1 ? p[j].x ++ : swap(p[j], p[-- n]);
            }
            f[xl] += c;
            dfs_compact(n, xl + 1, xr, yl, yr);
            f[xl] -= c, n = n_;
            for (int i = 0; i < n; i ++) p[i] = q[i];
            //右边
            for (c = 0; (j = get_id_by_x(xr)) != -1; c ++) {
                jj = get_id_by_xy(p[j].x - 1, p[j].y);
                jj == -1 ? p[j].x -- : swap(p[j], p[-- n]);
            }
            f[xr - 1] += c;
            dfs_compact(n, xl, xr - 1, yl, yr);
            f[xr - 1] -= c, n = n_;
            for (int i = 0; i < n; i ++) p[i] = q[i];
            //下边
            for (c = 0; (j = get_id_by_y(yl)) != -1; c ++) {
                jj = get_id_by_xy(p[j].x, p[j].y + 1);
                jj == -1 ? p[j].y ++ : swap(p[j], p[-- n]);
            }
            f[N + yl] += c;
            dfs_compact(n, xl, xr, yl + 1, yr);
            f[N + yl] -= c, n = n_;
            for (int i = 0; i < n; i ++) p[i] = q[i];
            //上边
            for (c = 0; (j = get_id_by_y(yr)) != -1; c ++) {
                jj = get_id_by_xy(p[j].x, p[j].y - 1);
                jj == -1 ? p[j].y -- : swap(p[j], p[-- n]);
            }
            f[N + yr - 1] += c;
            dfs_compact(n, xl, xr, yl, yr - 1);
            f[N + yr - 1] -= c, n = n_;
            for (int i = 0; i < n; i ++) p[i] = q[i];
            return;
        }

        // printf("error\n");
        // printf("n=%d, x=[%d,%d],y=[%d,%d], c=%d,%d,%d,%d  j=%d,%d,%d,%d\n", 
        //     n, xl, xr, yl, yr,
        //     cxl, cxr, cyl, cyr,
        //     get_id_by_xy(xl, yl),
        //     get_id_by_xy(xl, yr),
        //     get_id_by_xy(xr, yl),
        //     get_id_by_xy(xr, yr)
        // );
        // for (int i = 0; i < n; i ++) {
        //     printf("(%d,%d) ", p[i].x, p[i].y);
        // }
        // printf("\n");
    }

    void reduce_gs(vector<int*> &g) {
        auto cmp_f = [] (int* f0, int* f1) {
            int t0 = 0, t1 = 0;
            for (int i = 0; i < 14; i ++) {
                t0 += f0[i] < f1[i];
                t1 += f0[i] > f1[i];
            }
            if (t0 && !t1) return -1;   //f0 < f1
            if (!t0 && t1) return 1;    //f0 > f1
            if (t0 && t1) return 2;     //f0 != f1;
            return 0;                   //f0 == f1;
        };
        int n = (int)g.size();
        vector<int*> gg;
        for (int i = 0; i < (int)g.size(); i ++) {
            int kp = 1;
            for (int j = 0; j < (int)gg.size(); j ++) {
                int t = cmp_f(g[i], gg[j]);
                if (t == -1) {
                    delete[] gg[j];
                    gg[j] = gg.back();
                    gg.pop_back();
                    j --;
                } else if (t == 1 || t == 0) {
                    kp = 0;
                    break;
                }
            }
            kp ? gg.push_back(g[i]) : delete[] g[i];
        }
        g = gg;
    }

    void main() {
        for (int i = fac[0] = 1; i <= N; i ++) fac[i] = fac[i - 1] * i;
        for (int i = 0; i < N; i ++) a[i] = i;
        int max_sz = 0;
        for (rk = 0; ; rk ++) {
            for (int i = 0; i < N; i ++) p[i] = Point(i, a[i]);
            for (int i = 0; i < N; i ++) f[i] = f[N + i] = 0;

            // printf("rk=%d, a=", rk);
            // for (int i = 0; i < N; i ++) printf("%d,", a[i]);
            // printf("\n");

            dfs_compact(N, 0, N - 1, 0, N - 1);

            // printf("    gs.sz=%d\n", (int)gs[rk].size());
            reduce_gs(gs[rk]);
            // printf("    gs.sz=%d\n", (int)gs[rk].size());
            max_sz = max(max_sz, (int)gs[rk].size());
            // for (int k = 0; k < (int)gs[rk].size(); k ++) {
            //     int *g = gs[rk][k];
            //     printf("    ");
            //     for (int i = 0; i < 14; i ++) printf("%d,", g[i]);
            //     printf("\n");
            // }



            for (int i = 0; i < N; i ++) {
                assert(p[i].x == i && p[i].y == a[i]);
            }
            if (!next_permutation(a, a + N)) break;
        }
        // printf("max_sz=%d\n", max_sz);
    }

    void test() {
        printf("[][][]test:\n");
        N = 7;
        for (int i = fac[0] = 1; i <= N; i ++) fac[i] = fac[i - 1] * i;
        rk = 2078;
        if (1) {
            static int vis[MAX_N];
            int tmp = rk;
            for (int i = 0; i < N; i ++) vis[i] = 0;
            for (int i = 0; i < N; i ++) {
                for (int j = 0; j < N; j ++) {
                    if (vis[j]) {
                        continue;
                    } else if (tmp < fac[N - 1 - i]) {
                        vis[a[i] = j] = 1;
                        break;
                    } else {
                        tmp -= fac[N - 1 - i];
                    }
                }
            }
        }

        
        for (int i = 0; i < N; i ++) p[i] = Point(i, a[i]);
        for (int i = 0; i < N; i ++) f[i] = f[N + i] = 0;

        printf("rk=%d, a=", rk);
        for (int i = 0; i < N; i ++) printf("%d,", a[i]);
        printf("\n");
        for (int i = 0; i < N; i ++) {
            printf("(%d,%d) ", p[i].x, p[i].y);
        }
        printf("\n");

        dfs_compact(N, 0, N - 1, 0, N - 1);

        printf("    gs.sz=%d\n", (int)gs[rk].size());
        reduce_gs(gs[rk]);
        printf("    gs.sz=%d\n", (int)gs[rk].size());
        for (int k = 0; k < (int)gs[rk].size(); k ++) {
            int *g = gs[rk][k];
            printf("    ");
            for (int i = 0; i < 14; i ++) printf("%d,", g[i]);
            printf("\n");
        }

        exit(0);
    }
}


int T, A, C, Mx, My, Sx, Sy;
char Ty[5];

void solve_one() {
    static Point p[MAX_N];
    static int rk, ans, fv[14];

    auto create_data = [&] {
        const int B = 0xffff;
        for (int i = 0; i < N; i ++) {
            p[i].x = Sx % Mx, p[i].y = Sy % My;
            if (Ty[0] == 'B' && i < 3) {
                p[i].x += Mx, p[i].y += My;
            }
            Sx = 1ll * Sx * A + C >> 16 & B;
            Sy = 1ll * Sy * A + C >> 16 & B;
        }
    };
    auto cmp_by_x = [] (const Point &a, const Point &b) {
        return a.x < b.x;
    };
    auto cmp_by_y = [] (const Point &a, const Point &b) {
        return a.y < b.y;
    };

    create_data();

    // printf("p=");
    // for (int i = 0; i < N; i ++) printf("(%d,%d)", p[i].x, p[i].y);
    // printf("\n");

    sort(p, p + N, cmp_by_y);
    for (int i = 0; i + 1 < N; i ++) fv[N + i] = p[i + 1].y - p[i].y;
    for (int i = 0; i < N; i ++) p[i].y = i;
    sort(p, p + N, cmp_by_x);
    for (int i = 0; i + 1 < N; i ++) fv[i] = p[i + 1].x - p[i].x;
    for (int i = 0; i < N; i ++) p[i].x = i;
    
    // printf("p=");
    // for (int i = 0; i < N; i ++) printf("(%d,%d)", p[i].x, p[i].y);
    // printf("\n");
    // printf("fv=");
    // for (int i = 0; i < 14; i ++) printf("%d,", fv[i]);
    // printf("\n");

    rk = 0;
    for (int i = 0; i < N; i ++) {
        int c = 0;
        for (int j = i + 1; j < N; j ++) c += p[i].y > p[j].y;
        rk += c * fac[N - i - 1];
    }
    // printf("rk=%4d  ", rk);
    ans = 1e9;
    for (int* f: gs[rk]) {
        int s = 0;
        for (int j = 0; j < 14; j ++) s += f[j] * fv[j];
        ans = ans > s ? s : ans;
    }
    printf("%d\n", ans);
    // write_int(ans), write_char('\n');
}
int main() {
    // Init::test();

    scanf("%d%d", &T, &N);
    Init::main();
    fprintf(stderr, "init clock=%d\n", clock());
    scanf("%d%d%d%d%d%d%s", &A, &C, &Mx, &My, &Sx, &Sy, Ty);
    for (int i = 0; i < T; i ++) solve_one();
    write_flush();
    fprintf(stderr, "solve clock=%d\n", clock());
    return 0;
}