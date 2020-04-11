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
int yy[MAX_N], Y;

int main() {
    srand(time(0));
    string fn = "data/data4.in", tmp;
    N = 1000000;
    M = 800000;
    Q = 1000000;
    FILE* fout = fopen(fn.c_str(), "w");
    fprintf(fout, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        c[i] = (rand() << 15 | rand()) % (M / 10 + 1);
        if (rand() % 10000) c[i] = M - c[i];
        fprintf(fout, "%d%c", c[i], i < N ? ' ' : '\n');
    }
    fprintf(fout, "%d\n", Q);
    Y = 10;
    for (int i = 1; i <= Y; i ++) {
        yy[i] = (rand() << 15 | rand()) % M + 1;
    }
    for (int i = 1; i <= Q; i ++) {
        int op = rand() % 18 + 1;
        if (op  <= 9) { //add
            int x, y, yt = rand() % 20;
            do {
                x = (rand() << 15 | rand()) % N + 1;
                y = yt ? yy[rand() % Y + 1] : (rand() << 15 | rand()) % M + 1;
                int b = cd == 0 ?   //=0空地 =1箱子
                    y <= c[x] && !D.count(Point(x, y)) || y > c[x] && A.count(Point(x, y)) :
                    y <= M - c[x] && A.count(Point(x, y)) || y > M - c[x] && !D.count(Point(x, y));
                if (b == 0) break;
            } while (1);
            fprintf(fout, "add %d %d\n", x, y);
            A.insert(Point(x, y));
        } else if (op <= 18) {
            int x, y;
            if (op <= 10) {
                x = (rand() << 15 | rand()) % N + 1;
                y = (rand() << 15 | rand()) % M + 1;
            } else if (A.size() == 0 || op <= 14) {
                x = (rand() << 15 | rand()) % N + 1;
                y = yy[rand() % Y + 1];
            } else {
                do {
                    int x0 = (rand() << 15 | rand()) % N + 1;
                    auto it = A.lower_bound(Point(x0, 0));
                    if (it != A.end()) {
                        x = it->x;
                        y = it->y;
                        break;
                    }
                } while (1);
            }
            int d = rand() % 2;
            fprintf(fout, "%s %d %d\n", d ? "qu" : "qd", x, y);
        } else {
            int d = rand() % 2;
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