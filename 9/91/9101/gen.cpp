#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int sid, pid;

typedef double f64;
const int MAX_N = 80000 + 5;
const int MAX_Q = 300000 + 5;

struct Point {
    int x, y, t;
    Point() : x(0), y(0), t(0) {}
    Point(int x_, int y_, int t_) : x(x_), y(y_), t(t_) {}
};
struct Query {
    int c, f;
    Query() : c(0), f(0) {}
    Query(int c_, int f_) : c(c_), f(f_) {}
};
int N, M, Q;
Point a[MAX_N], b[MAX_N];
Query q[MAX_Q];

void gen_write() {
    f64 x, y, t, c;
    static char fn[100];
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d %d\n", N, M, Q);
    x = a[0].x * 0.01;
    y = a[0].y * 0.01;
    fprintf(f, "%.2lf %.2lf ", x, y);
    x = b[0].x * 0.01;
    y = b[0].y * 0.01;
    fprintf(f, "%.2lf %.2lf\n", x, y);
    for (int i = 1; i <= N; i ++) {
        x = a[i].x * 0.01;
        y = a[i].y * 0.01;
        t = a[i].t * 0.01;
        fprintf(f, "%.2lf %.2lf %.2lf\n", x, y, t);
    }
    for (int i = 1; i <= M; i ++) {
        x = b[i].x * 0.01;
        y = b[i].y * 0.01;
        t = b[i].t * 0.01;
        fprintf(f, "%.2lf %.2lf %.2lf\n", x, y, t);
    }
    for (int i = 1; i <= Q; i ++) {
        c = q[i].c * 0.01;
        fprintf(f, "%.2lf %d\n", c, q[i].f);
    }
    fclose(f);
    sprintf(fn, "std1.exe < data/%d-%02d.in > data/%d-%02d.ans", sid, pid, sid, pid);
    system(fn);
}

void gen_one(int N_, int Q_, int nm = 0) {
    N = M = N_;
    if (nm & 1) N -= Rand() % (N / 10);
    if (nm & 2) M -= Rand() % (M / 10);
    Q = Q_;
    int X = 10000 * 100;
    int D = 10 * 100;
    int T = 600 * 100;
    T = min(T, 60000 * 100 / N_);
    printf("gen_one: N=%d, M=%d, Q=%d, T=%d\n", N, M, Q, T);
    a[0].x = Rand() % (X + 1);
    a[0].y = Rand() % (X + 1);
    b[0].x = Rand() % (X + 1);
    b[0].y = Rand() % (X + 1);
    a[0].t = b[0].t = 0;
    vector<int> gd;
    for (int i = 1, j = 1; i <= N || j <= M; ) {
        int t1 = Rand() % 50, dx, dy;
        if (t1 == 0) {//有1/50的概率，生成一段距离恒定的时间
            if (i + 1 > N || j + 1 > M) continue;
            if (a[i - 1].t == b[j - 1].t) continue;
            //先走到同一时刻，并让距离是整数
            auto gen_dxdy_345 = [&] () -> void {
                do {
                    dy = Rand() % (X * 2 + 1) - X;
                } while (dy % 4 != 0);
                dx = dy * 0.75;
                if (Rand() % 2) dy *= -1;
                if (Rand() % 2) swap(dx, dy);
            };
            Point *s, *t;
            if (a[i - 1].t < b[j - 1].t) {
                s = &b[j - 1], t = &a[i], i ++;
            } else {
                s = &a[i - 1], t = &b[j], j ++;
            }
            t->t = s->t;
            while (1) {
                gen_dxdy_345();
                t->x = s->x + dx;
                t->y = s->y + dy;
                if (t->x < 0 || t->x > X) continue;
                if (t->y < 0 || t->y > X) continue;
                break;
            }
            //把这个距离保存下来供查询
            int d = max(abs(dx), abs(dy)) * 1.25;
            gd.push_back(d);
            //再以相同的速度向量，各走一段时间
            while (1) {
                dx = Rand() % (D * 2 + 1) - D;
                dy = Rand() % (D * 2 + 1) - D;
                int ti = Rand() % min(T, X / D) + 1;
                int tj = Rand() % min(T, X / D) + 1;
                a[i].x = a[i - 1].x + dx * ti;
                a[i].y = a[i - 1].y + dy * ti;
                a[i].t = a[i - 1].t + ti;
                if (a[i].x < 0 || a[i].x > X) continue;
                if (a[i].y < 0 || a[i].y > X) continue;
                b[j].x = b[j - 1].x + dx * tj;
                b[j].y = b[j - 1].y + dy * tj;
                b[j].t = b[j - 1].t + tj;
                if (b[j].x < 0 || b[j].x > X) continue;
                if (b[j].y < 0 || b[j].y > X) continue;
                break;
            }
            i ++, j ++;
        } else {
            //让时间较短的一个人随便走走
            Point *s, *t;
            if (i <= N && (j > M || a[i - 1].t <= b[i - 1].t)) {
                s = &a[i - 1], t = &a[i], i ++;
            } else {
                s = &b[j - 1], t = &b[j], j ++;
            }
            t->t = s->t + Rand() % T + 1;
            int t2 = Rand() % 21;
            if (t2 == 0) {  //有1/21概率不动
                t->x = s->x;
                t->y = s->y;
            } else if (t2 <= 10) {    //有10/21的概率走小步
                while (1) {
                    dx = Rand() % (D * 2 + 1) - D;
                    dy = Rand() % (D * 2 + 1) - D;
                    t->x = s->x + dx;
                    t->y = s->y + dy;
                    if (t->x < 0 || t->x > X) continue;
                    if (t->y < 0 || t->y > X) continue;
                    break;
                }
            } else {    //剩下10/21的概率走大步
                t->x = Rand() % (X + 1);
                t->y = Rand() % (X + 1);
            }
        }
    }
    T = max(a[N].t, b[M].t);
    assert(T <= 60000 * 100);
    a[N].t = b[M].t = T;
    if (N > 10 && gd.size() == 0) {   //如果没有距离恒定的时间段，就重来
        printf("sid=%d, pid=%d, gd.size=0\n", sid, pid);
        return gen_one(N_, Q_);
    }
    // 生成询问
    if (gd.size() > Q >> 3) {    //避免距离恒定的询问过多
        gd.resize(Q >> 3);
    }
    X *= sqrt(2);
    for (int i = 1; i <= Q; i ++) {
        if (i <= (int)gd.size()) {
            q[i].c = gd[i - 1];
        } else {
            q[i].c = Rand() % (X + 1);
            if (Rand() % 50 == 0) q[i].c += X;
        }
        q[i].f = Rand() % (N + M) + 1;
        if (Rand() % 3) q[i].f = (q[i].f + 3) / 4;
    }
    shuffle(q + 1, q + 1 + Q, Rand);    //不妨打乱
    gen_write();
}


int main() {
    Rand.seed(0x910b);
    int n, q;

    sid = 1, pid = 0, n = 500, q = 1000;
    gen_one(1, q);
    gen_one(n, q, 1);
    gen_one(n, q, 2);
    gen_one(n, q, 3);
    gen_one(n, q, 0);

    sid = 2, pid = 0, n = 20000, q = 20000;
    gen_one(n, q, 1);
    gen_one(n, q, 2);
    gen_one(n, q, 3);
    gen_one(n, q, 0);
    gen_one(n, q, 0);

    sid = 3, pid = 0, n = 40000, q = 50000;
    gen_one(n, q, 1);
    gen_one(n, q, 2);
    gen_one(n, q, 3);
    gen_one(n, q, 0);
    gen_one(n, q, 0);

    sid = 4, pid = 0, n = 80000, q = 300000;
    gen_one(n, q, 1);
    gen_one(n, q, 2);
    gen_one(n, q, 3);
    gen_one(n, q, 0);
    gen_one(n, q, 0);

    sid = 5, pid = 0, n = 50, q = 100;
    gen_one(n, q, 0);

    return 0;
}