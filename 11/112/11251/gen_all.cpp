#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11251);
int pid;
char fn[10000];

const int MAX_N = 100000 + 5;

void gen_small() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 500 / 4;
    int N = 4;
    int V = 1e9;
    
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        fprintf(f, "%d\n", N);

        static int vx[MAX_N], vy[MAX_N];
        set<int> sx, sy;
        for (int i = 1; i <= N; i ++) {
            do {
                vx[i] = Rand() % (V * 2 + 1) - V;
            } while (sx.count(vx[i]));
            sx.insert(vx[i]);
            do {
                vy[i] = Rand() % (V * 2 + 1) - V;
            } while (sy.count(vy[i]));
            sy.insert(vy[i]);
        }

        int X = 4, Y = 4;
        set<pair<int,int>> ps;
        for (int i = 1; i <= N; i ++) {
            int x, y;
            do {
                x = Rand() % X + 1;
                y = Rand() % Y + 1;
            } while (ps.count(make_pair(x, y)));
            ps.insert(make_pair(x, y));
            fprintf(f, "%d %d\n", vx[x], vy[y]);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}
void gen_big(int T, int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int V = 1e9;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        fprintf(f, "%d\n", N);

        static int vx[MAX_N], vy[MAX_N];
        set<int> sx, sy;
        for (int i = 1; i <= N; i ++) {
            do {
                vx[i] = Rand() % (V * 2 + 1) - V;
            } while (sx.count(vx[i]));
            sx.insert(vx[i]);
            do {
                vy[i] = Rand() % (V * 2 + 1) - V;
            } while (sy.count(vy[i]));
            sy.insert(vy[i]);
        }

        int X = Rand() % N + 1;
        int Y = Rand() % N + 1;
        static int x[MAX_N], y[MAX_N];
        set<pair<int,int>> ps;
        for (int i = 1, j = 0; i <= N; i ++) {
            int flag = i % 2 == 0 || i > 1 && Rand() % 30;
            if (tid % 2 == 0) flag = i > 1 && Rand() % 30;
            do {
                x[i] = Rand() % X + 1;
                y[i] = Rand() % Y + 1;
                if (flag) {
                    if (Rand() % 2) x[i] = x[i - 1];
                    else y[i] = y[i - 1];
                }
            } while (ps.count(make_pair(x[i], y[i])));
            ps.insert(make_pair(x[i], y[i]));
            fprintf(f, "%d %d\n", vx[x[i]], vy[y[i]]);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_small();
    gen_big(1, 500);
    gen_big(10, 1e5);
}