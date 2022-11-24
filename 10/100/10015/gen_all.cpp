#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x100d);
int sid, pid;
char fn[1000];

const int MAX_N = 500 + 5;

int N, K;
struct PointPair {
    int x1, y1, x2, y2;
    inline int dis() {
        return abs(x1 - x2) + abs(y1 - y2);
    }
} a[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, K);
    for (int i = 1; i <= N; i ++) {
        if (a[i].x1 > a[i].x2) {
            swap(a[i].x1, a[i].x2);
            swap(a[i].y1, a[i].y2);
        }
        fprintf(f, "%d %d %d %d\n", a[i].x1, a[i].y1, a[i].x2, a[i].y2);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}
void gen_rand(int N_, int K_) {
    if (K_ == 1e9 && (~pid & 1)) {
        K_ -= Rand() % (K / 10);
    }
    N = N_, K = K_;
    printf("gen_rand: N=%d, K=%d\n", N, K);
    for (int i = 1; i <= N; i ++) {
        do {
            a[i].x1 = Rand() % K + 1;
            a[i].y1 = Rand() % K + 1;
            a[i].x2 = Rand() % K + 1;
            a[i].y2 = Rand() % K + 1;
        } while (a[i].x1 == a[i].x2 || a[i].y1 == a[i].y2);
    }
    gen_write();
}
void gen_near(int N_, int K_, int D) {
    if (K_ == 1e9 && (~pid & 1)) {
        K_ -= Rand() % (K / 10);
    }
    N = N_, K = K_;
    printf("gen_near: N=%d, K=%d\n", N, K);
    for (int i = 1; i <= N; i ++) {
        do {
            a[i].x1 = Rand() % K + 1;
            a[i].y1 = Rand() % K + 1;
            int d = Rand() % (D - 1) + 2;
            int dx = Rand() % (d + 1);
            int dy = d - dx;
            if (Rand() & 1) dx = -dx;
            if (Rand() & 1) dy = -dy;
            a[i].x2 = a[i].x1 + dx;
            a[i].y2 = a[i].y1 + dy;
        } while (a[i].x2 < 1 || a[i].x2 > K || a[i].y2 < 1 || a[i].y2 > K || a[i].x1 == a[i].x2 || a[i].y1 == a[i].y2);
    }
    gen_write();
}

int main() {
    sid = 1, pid = 0;
    gen_rand(100, 100);
    gen_near(100, 100, 2);
    gen_near(100, 100, 5);
    gen_near(100, 100, 10);

    sid = 2, pid = 0;
    gen_rand(0, 1e9);
    gen_rand(0, 1e9);

    sid = 3, pid = 0;
    gen_rand(1, 1e9);
    gen_rand(1, 1e9);
    gen_near(1, 1e9, 10);

    sid = 4, pid = 0;
    gen_rand(2, 1e9);
    gen_rand(2, 1e9);
    gen_near(2, 1e9, 10);

    sid = 5, pid = 0;
    gen_rand(100, 1e9);
    gen_rand(100, 1e9);
    gen_near(100, 1e9, 2);
    gen_near(100, 1e9, 10);
    gen_near(100, 1e9, 1000);
    gen_near(100, 1e9, 100000);

    sid = 6, pid = 0;
    gen_rand(300, 1e9);
    gen_rand(300, 1e9);
    gen_near(300, 1e9, 2);
    gen_near(300, 1e9, 10);
    gen_near(300, 1e9, 1000);
    gen_near(300, 1e9, 100000);

    sid = 7, pid = 0;
    gen_rand(400, 1e9);
    gen_rand(400, 1e9);
    gen_near(400, 1e9, 2);
    gen_near(400, 1e9, 10);
    gen_near(400, 1e9, 1000);
    gen_near(400, 1e9, 100000);

    sid = 8, pid = 0;
    gen_rand(500, 1e9);
    gen_rand(500, 1e9);
    gen_near(500, 1e9, 2);
    gen_near(500, 1e9, 10);
    gen_near(500, 1e9, 1000);
    gen_near(500, 1e9, 100000);

    return 0;
}