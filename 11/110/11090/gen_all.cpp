#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11090);
int pid;
char fn[1000];

const int MAX_N = 300000 + 5;
const int MAX_M = MAX_N * 4;

struct Point {
    int x, y;
} a[MAX_N], b[MAX_N];

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int V = 1e8;
    int Q = N;
    if (pid == 2) N -= Rand() % 10;
    if (pid == 3) Q -= Rand() % 10;
    set<int> sx, sy;

    // 先搞一个近似菱形◇的区域
    int n = N * 0.2;
    static int vx[MAX_N], vy[MAX_N];
    for (int i = 1; i <= n * 4; i ++) {
        while (vx[i] = Rand() % (V + 1), sx.count(vx[i]));
        while (vy[i] = Rand() % (V + 1), sy.count(vy[i]));
        sx.insert(vx[i]);
        sy.insert(vy[i]);
    }
    sort(vx + 1, vx + 1 + n * 2);
    sort(vx + 1 + n * 2, vx + 1 + n * 4);
    sort(vy + 1, vy + 1 + n * 2);
    sort(vy + 1 + n * 2, vy + 1 + n * 4);
    for (int i = 1; i <= n * 4; i ++) {
        a[i].x = vx[i];
    }
    for (int i = 1; i <= n; i ++) {
        a[i + n * 0].y = vy[n + 1 - i];
        a[i + n * 1].y = vy[n * 2 + i];
        a[i + n * 2].y = vy[n + i];
        a[i + n * 3].y = vy[n * 4 + 1 - i];
    }

    // 然后去外面生成一些散点
    int Xl = min(vx[1], vx[1 + n * 2]);
    int Xr = max(vx[n * 2], vx[n * 4]);
    int Yl = min(vy[1], vy[1 + n * 2]);
    int Yr = max(vy[n * 2], vy[n * 4]);
    for (int i = 1 + n * 4; i <= N; i ++) {
        while (1) {
            a[i].x = Rand() % (V + 1);
            a[i].y = Rand() % (V + 1);
            if (sx.count(a[i].x)) continue;
            if (sy.count(a[i].y)) continue;
            if (a[i].x < Xl || a[i].x > Xr) break;
            if (a[i].y < Yl || a[i].y > Yr) break;
            int j = lower_bound(vx + 1, vx + 1 + n * 2, a[i].x) - vx;
            if (j == 1 || j > n * 2) continue;
            if (a[i].y < min(a[j - 1].y, a[j].y)) break;
            j = lower_bound(vx + 1 + n * 2, vx + 1 + n * 4, a[i].x) - vx;
            if (j == 1 + n * 2 || j > n * 4) continue;
            if (a[i].y > max(a[j - 1].y, a[j].y)) break;
        }
        sx.insert(a[i].x);
        sy.insert(a[i].y);
    }

    fprintf(f, "%d %d\n", N, Q);
    // shuffle(a + 1, a + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", a[i].x, a[i].y);
    }
    for (int i = 1; i <= Q; i ++) {
        while (b[i].x = Rand() % (V + 1), sx.count(b[i].x));
        while (b[i].y = Rand() % (V + 1), sy.count(b[i].y));
        sx.insert(b[i].x);
        sy.insert(b[i].y);
        fprintf(f, "%d %d\n", b[i].x, b[i].y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(100);
    gen_one(1000);
    gen_one(50000);
    gen_one(100000);
    gen_one(300000);
    return 0;
}