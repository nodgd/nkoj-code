#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x11086);
int sid, pid;
char fn[1000];

const int MAX_N = 300000 + 5;

struct Point {
    int x, y;
    bool operator < (const Point &t) const {
        return x < t.x || x == t.x && y < t.y;
    }
};

void gen_one(int N, int Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int M = N;
    int A = 1e9;
    if (pid > 1) (Rand() & 1 ? N : M) -= Rand() % 10 + 1;

    static Point a[MAX_N], b[MAX_N];
    static int vx[MAX_N], vy[MAX_N];

    set<Point> sa;
    for (int i = 1; i <= N; i ++) {
        do {
            a[i].x = Rand() % A + 1;
            a[i].y = Rand() % A + 1;
            if (i > 1 && Rand() % 50 == 0) {
                a[i].x = a[Rand() % (i - 1) + 1].x;
            }
            if (i > 1 && Rand() % 50 == 0) {
                a[i].y = a[Rand() % (i - 1) + 1].y;
            }
        } while (sa.count(a[i]));
        sa.insert(a[i]);
    }

    set<int> sx, sy;
    for (int i = 1; i <= M; i ++) {
        do {
            vx[i] = Rand() % A + 1;
        } while (sx.count(vx[i]));
        do {
            vy[i] = Rand() % A + 1;
        } while (sy.count(vy[i]));
        sx.insert(vx[i]);
        sy.insert(vy[i]);
    }

    if (Ty == 1) {
        shuffle(vx + 1, vx + 1 + M, Rand);
        shuffle(vy + 1, vy + 1 + M, Rand);
    } else if (Ty == 2 || Ty == 4) {
        sort(vx + 1, vx + 1 + M);
        sort(vy + 1, vy + 1 + M);
        shuffle(vx + 1 + M / 3, vx + 1 + M - M / 3, Rand);
        shuffle(vy + 1 + M / 3, vy + 1 + M - M / 3, Rand);
    } else if (Ty == 3 || Ty == 5) {
        sort(vx + 1, vx + 1 + M);
        sort(vy + 1, vy + 1 + M);
        for (int i = 1; i <= M; i ++) {
            shuffle(vx + i, vx + min(i + 10, M + 1), Rand);
            shuffle(vy + i, vy + min(i + 10, M + 1), Rand);
        }
    }
    for (int i = 1; i <= M; i ++) {
        b[i].x = vx[i];
        b[i].y = vy[i];
    }
    if (Ty == 4 || Ty == 5) {
        shuffle(b + 1, b + 1 + M, Rand);
    }


    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", a[i].x, a[i].y);
    }
    fprintf(f, "%d\n", M);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", b[i].x, b[i].y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(5e3, 1);

    sid = 2, pid = 0;
    gen_one(5e4, 1);
    
    sid = 3, pid = 0;
    gen_one(3e5, 1);
    gen_one(3e5, 2);
    gen_one(3e5, 3);
    gen_one(3e5, 4);
    gen_one(3e5, 5);
    return 0;
}