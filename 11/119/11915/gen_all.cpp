#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11915);
int sid, pid;
char fn[1000];

const int MAX_N = 2500 + 5;

void gen_one(int N, int M, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static char a[MAX_N][MAX_N];

    if (Ty == "bad1") {
        N -= Rand() % 3 + 1;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                a[i][j] = 'a';
            }
        }
    } else if (Ty == "bad2") {
        M -= Rand() % 3 + 1;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                a[i][j] = 'a' + (i + j & 1);
            }
        }
    } else if (Ty == "rand") {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                a[i][j] = 'a' + (Rand() & 1);
            }
        }
    } else if (Ty == "good") {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                a[i][j] = 0;
            }
        }
        function<void(int,int,int,int)> solve = [&] (int xl, int xr, int yl, int yr) {
            if (xl > xr || yl > yr) return;
            vector<int> vx, vy;
            for (int x = xl; x <= xr; x ++) {
                if (Rand() % 7 == 0) vx.push_back(x);
            }
            for (int y = yl; y <= yr; y ++) {
                if (Rand() % 7 == 0) vy.push_back(y);
            }
            char c = 'a' + Rand() % 2;
            for (int x: vx) {
                for (int y = yl; y <= yr; y ++) {
                    a[x][y] = c;
                }
            }
            for (int x = xl; x <= xr; x ++) {
                for (int y: vy) {
                    a[x][y] = c;
                }
            }
            for (int i = 0; i <= vx.size(); i ++) {
                for (int j = 0; j <= vy.size(); j ++) {
                    solve(
                        i ? vx[i - 1] + 1 : xl,
                        i < vx.size() ? vx[i] - 1 : xr,
                        j ? vy[j - 1] + 1 : yl,
                        j < vy.size() ? vy[j] - 1 : yr
                    );
                }
            }
        };
        solve(1, N, 1, M);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (!a[i][j]) {
                    fprintf(stderr, "!");
                }
            }
        }
    }

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        a[i][M + 1] = 0;
        fprintf(f, "%s\n", a[i] + 1);
    }
    fclose(f);
    sprintf(fn, "abcd.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(50, 50, "good");
    gen_one(50, 50, "rand");
    gen_one(50, 50, "bad1");
    gen_one(50, 50, "bad2");

    sid = 2, pid = 0;
    gen_one(150, 150, "good");
    gen_one(150, 150, "rand");

    sid = 3, pid = 0;
    gen_one(150, 2500, "good");
    gen_one(150, 2500, "rand");

    sid = 4, pid = 0;
    gen_one(1200, 2500, "good");
    gen_one(1200, 2500, "rand");

    sid = 5, pid = 0;
    gen_one(2500, 2500, "good");
    gen_one(2500, 2500, "rand");
    gen_one(2500, 2500, "bad1");
    gen_one(2500, 2500, "bad2");
}