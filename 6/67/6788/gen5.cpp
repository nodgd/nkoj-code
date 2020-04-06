#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000000 + 5;

struct Point {
    int x, y;
    Point(int x_ = 0, int y_ = 0) : x(x_), y(y_) { }
    bool operator < (const Point &b) const { return x < b.x || (x == b.x && y < b.y); }
};

int N, M, Q;
set<Point> A, D;
int cd, c[MAX_N];   //cf=0靠左 =1靠右
int yy[MAX_N], xx[MAX_N], n;

int main() {
    srand(time(0));
    string fn = "data/data5.in", tmp;
    N = 1000000;
    M = 1000000;
    Q = 1000000;
    FILE* fout = fopen(fn.c_str(), "w");
    fprintf(fout, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        c[i] = (rand() << 15 | rand()) % (M / 10 + 1);
        c[i] = M - c[i];
        fprintf(fout, "%d%c", c[i], i < N ? ' ' : '\n');
    }
    fprintf(fout, "%d\n", Q);
    n = 30;
    for (int i = 1; i <= n; i ++) {
        xx[i] = (rand() << 15 | rand()) % N + 1;
        yy[i] = (rand() << 15 | rand()) % (M - M / 10) + 1;
    }
    sort(xx + 1, xx + 1 + n);
    sort(yy + 1, yy + 1 + n);
    for (int i = 1; i <= Q; i ++) {
        int op = rand() % 18 + 1;
        if (i % (Q / 100) == 1) op = 19;
        if (op  <= 9) { //add, del
            int x, y;
            if (op <= 1) {
                do {
                    x = (rand() << 15 | rand()) % N + 1;
                    y = (rand() << 15 | rand()) % M + 1;
                    if (*lower_bound(xx + 1, xx + 1 + n, x) != x &&
                        *lower_bound(yy + 1, yy + 1 + n, y) != y) break;
                } while (1);
            } else {
                x = xx[rand() % n + 1];
                y = yy[rand() % n + 1];
            }
            int b = cd == 0 ?   //=0空地 =1箱子
                y <= c[x] && !D.count(Point(x, y)) || y > c[x] && A.count(Point(x, y)) :
                y <= M - c[x] && A.count(Point(x, y)) || y > M - c[x] && !D.count(Point(x, y));
            fprintf(fout, "%s %d %d\n", b ? "del" : "add", x, y);
            if (b) {
                if (A.count(Point(x, y))) A.erase(Point(x, y));
                else D.insert(Point(x, y));
            } else {
                if (D.count(Point(x, y))) D.erase(Point(x, y));
                else A.insert(Point(x, y));
            }
        } else if (op <= 18) {
            int x, y;
            if (op <= 10) {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % M + 1;
            } else {
                x = (rand() << 15 | rand()) % N + 1;
                y = yy[rand() % n + 1];
            }
            int d = rand() % 2;
            fprintf(fout, "%s %d %d\n", d ? "qu" : "qd", x, y);
        } else {
            int d = !cd;
            for (Point p: A) c[p.x] ++;
            for (Point p: D) c[p.x] --;
            A.clear(), D.clear();
            fprintf(fout, d ? "right\n" : "left\n");
            cd = d;
        }
    }
    fclose(fout);
    printf("test:\n");
    tmp = "std1.exe < " + fn + " > std1.out";
    system(tmp.c_str());
    tmp = "std2.exe < " + fn + " > std2.out";
    system(tmp.c_str());
    system("fc std1.out std2.out");
    return 0;
}