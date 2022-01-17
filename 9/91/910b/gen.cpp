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
}

void gen_one(int N_, int Q_) {
    N = M = N_;
    if (Rand() % 4 == 0) N -= Rand() % (N / 10);
    if (Rand() % 4 == 0) M -= Rand() % (M / 10);
    Q = Q_;
    int X = 10000 * 100;
    int D = 10 * 100;
    int T = 600 * 100;
    a[0].x = Rand() % (X + 1);
    a[0].y = Rand() % (X + 1);
    b[0].x = Rand() % (X + 1);
    b[0].y = Rand() % (X + 1);
    a[0].t = b[0].t = 0;
    vector<int> gd;
    for (int i = 1, j = 1; i <= N || j <= M; ) {
        int t1 = Rand() % 20, dx, dy;
        if (t1 == 0) {
            if (i + 1 > N || j + 1 > M) continue;
            if (a[i - 1].t == b[j - 1].t) continue;
            //先走到同一时刻，并让距离是整数
            if (a[i - 1].t < b[j - 1].t) {
                do {
                    dx = Rand() % (X * 2 + 1) - X;
                    if (dy % 4 != 0) continue;
                    dy = dx * 0.75;
                    if (Rand() % 2) dy *= -1;
                    if (Rand() % 2) swap(dx, dy);
                    a[i].x = b[j - 1].x + dx;
                    a[i].y = b[j - 1].y + dy;
                    if (a[i].x < 0 || a[i].x > X) continue;
                    if (a[i].y < 0 || a[i].y > X) continue;
                } while (0);
                a[i].t = b[j - 1].t, i ++;
            } else {
                do {
                    dx = Rand() % (X * 2 + 1) - X;
                    if (dy % 4 != 0) continue;
                    dy = dx * 0.75;
                    if (Rand() % 2) dy *= -1;
                    if (Rand() % 2) swap(dx, dy);
                    b[j].x = a[i - 1].x + dx;
                    b[j].y = a[i - 1].y + dy;
                    if (b[j].x < 0 || b[j].x > X) continue;
                    if (b[j].y < 0 || b[j].y > X) continue;
                } while (0);
                b[j].t = a[i - 1].t, j ++;
            }
            int d = max(abs(dx), abs(dy)) * 1.25;
            gd.push_back(d);
            //再以相同的速度向量，各走一段时间
            do {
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
            } while (0);
            i ++, j ++;
        } else {
            Point *s, *t;
            if (i <= N && (j > M || a[i - 1].t <= b[i - 1].t)) {
                s = &a[i - 1], t = &a[i], i ++;
            } else {
                s = &b[j - 1], t = &b[j], j ++;
            }
            t->t = s->t + Rand() % T + 1;
            int t2 = Rand() % 10;
            if (t2 == 0) {
                t->x = s->x;
                t->y = s->y;
            } else if (t2 < 5) {
                do {
                    dx = Rand() % (D * 2 + 1) - D;
                    dy = Rand() % (D * 2 + 1) - D;
                    t->x = s->x + dx;
                    t->y = s->y + dy;
                } while (t->x < 0 || t->x > X || t->y < 0 || t->y > X);
            } else {
                t->x = Rand() % (X + 1);
                t->y = Rand() % (X + 1);
            }
        }
    }
    if (gd.size() == 0) {
        return gen_one(N_, Q_);
    }
    T = max(a[N].t, b[M].t);
    X *= sqrt(2);
    for (int i = 1; i <= Q; i ++) {
        if (i <= (int)gd.size()) {
            q[i].c = gd[i - 1];
        } else {
            q[i].c = Rand() % (X + 1);
        }
        q[i].f = Rand() % (N + M) + 1;
    }
    shuffle(q + 1, q + 1 + Q, Rand);
    gen_write();
}


int main() {
    Rand.seed(0x910b);
    sid = 1, pid = 0;
    gen_one(500, 1000);
    return 0;
}