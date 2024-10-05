#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11604);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

struct Point {
    int x, y;
    bool operator < (const Point &t) const {
        return x < t.x || x == t.x && y < t.y;
    }
} a[MAX_N], b[MAX_N];


void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    printf("pid=%d, ", pid);

    set<Point> sp;
    static int ax[MAX_N], ay[MAX_N], bx[MAX_N], by[MAX_N];
    int X = 2e9 / 4;












    sp.clear();
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        assert(sp.count(a[i]) == 0);
        sp.insert(a[i]);
        fprintf(f, "%d %d\n", a[i].x - X * 2, a[i].y - X * 2);
    }
    for (int i = 1; i <= N; i ++) {
        assert(sp.count(b[i]) == 0);
        sp.insert(b[i]);
        fprintf(f, "%d %d\n", b[i].x - X * 2, b[i].y - X * 2);
    }
    fclose(f);
    sprintf(fn, "cp spj_nkoj.cpp data/%d.out", pid);
    system(fn);
}

int main() {
    gen_one(20);
    gen_one(20);
    gen_one(200);
    gen_one(200);
    gen_one(2000);
    gen_one(2000);
    gen_one(20000);
    gen_one(20000);
    gen_one(200000);
    gen_one(200000);
}