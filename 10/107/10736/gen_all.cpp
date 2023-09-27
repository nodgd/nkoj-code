#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10736);
int pid;
char fn[10000];

int N, M, Q;
char mp[1005][1005];


void gen_one(int N_, int M_, int Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    if (N == 1) {
        for (int i = 1, j = 1; j <= M; j ++) {
            int t = Rand() % 30;
            if (t == 0) mp[i][j] = 'L';
            else if (t == 1) mp[i][j] = 'R';
            else if (t & 1) mp[i][j] = 'U';
            else mp[i][j] = 'D';
        }
    } else if (M == 1) {
        for (int i = 1, j = 1; i <= N; i ++) {
            int t = Rand() % 30;
            if (t == 0) mp[i][j] = 'U';
            else if (t == 1) mp[i][j] = 'D';
            else if (t & 1) mp[i][j] = 'L';
            else mp[i][j] = 'R';
        }
    } else if (Ty == 0) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                mp[i][j] = "LRUD"[Rand() % 4];
            }
        }
    } else if (Ty == 1) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                mp[i][j] = ' ';
            }
        }
        for (int cnt = 0; cnt < N * M; ) {
            int x, y;
            do {
                x = Rand() % N + 1;
                y = Rand() % M + 1;
            } while (mp[x][y] != ' ');
            char c = "LRUD"[Rand() % 4];
            if (c == 'L' || c == 'R') {
                for (int i = x; i >= 1 && mp[i][y] == ' '; i --) {
                    mp[i][y] = c;
                    cnt ++;
                }
                for (int i = x + 1; i <= N && mp[i][y] == ' '; i ++) {
                    mp[i][y] = c;
                    cnt ++;
                }
            } else {
                for (int j = y; j >= 1 && mp[x][j] == ' '; j --) {
                    mp[x][j] = c;
                    cnt ++;
                }
                for (int j = y + 1; j <= M && mp[x][j] == ' '; j ++) {
                    mp[x][j] = c;
                    cnt ++;
                }
            }
        }
    } else if (Ty == 2) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                mp[i][j] = ' ';
            }
        }
        function<void(int,int,int,int)> gen_conq = [&] (int xl, int xr, int yl, int yr) {
            if (xl > xr || yl > yr) return;
            int ty = Rand() % 5 + 1 >> 1;
            if (ty == 1 && xr - xl >= 3) {
                int xm = Rand() % (xr - xl - 2) + xl + 1;
                for (int j = yl; j <= yr; j ++) {
                    mp[xl][j] = 'D';
                    mp[xm][j] = 'U';
                    mp[xm + 1][j] = 'D';
                    mp[xr][j] = 'U';
                }
                gen_conq(xl + 1, xm - 1, yl, yr);
                gen_conq(xm + 2, xr - 1, yl, yr);
            } else if (ty == 2 && yr - yl >= 3) {
                int ym = Rand() % (yr - yl - 2) + yl + 1;
                for (int i = xl; i <= xr; i ++) {
                    mp[i][yl] = 'R';
                    mp[i][ym] = 'L';
                    mp[i][ym + 1] = 'R';
                    mp[i][yr] = 'L';
                }
                gen_conq(xl, xr, yl + 1, ym - 1);
                gen_conq(xl, xr, ym + 2, yr - 1);
            } else {
                int xm = Rand() % (xr - xl + 1) + xl;
                int ym = Rand() % (yr - yl + 1) + yl;
                char c = "LRUD"[Rand() % 4];
                if (c == 'L' || c == 'R') {
                    for (int i = xl; i <= xr; i ++) {
                        mp[i][ym] = c;
                    }
                    gen_conq(xl, xr, yl, ym - 1);
                    gen_conq(xl, xr, ym + 1, yr);
                } else {
                    for (int j = yl; j <= yr; j ++) {
                        mp[xm][j] = c;
                    }
                    gen_conq(xl, xm - 1, yl, yr);
                    gen_conq(xm + 1, xr, yl, yr);
                }
            }
        };
        gen_conq(1, N, 1, M);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (mp[i][j] == ' ') {
                    mp[i][j] = "LRUD"[Rand() % 4];
                }
            }
        }
    } else if (Ty == 3) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                mp[i][j] = ' ';
            }
        }
        function<void(int,int,int,int)> gen_conq = [&] (int xl, int xr, int yl, int yr) {
            if (xr - xl < 2 || yr - yl < 2) return;
            for (int i = xl + 1; i <= xr - 1; i ++) {
                mp[i][yl] = 'R';
                mp[i][yr] = 'L';
            }
            for (int j = yl + 1; j <= yr - 1; j ++) {
                mp[xl][j] = 'D';
                mp[xr][j] = 'U';
            }
            int xm = xl + xr >> 1, ym = yl + yr >> 1;
            gen_conq(xl + 1, xm, yl + 1, ym);
            gen_conq(xl + 1, xm, ym + 1, yr - 1);
            gen_conq(xm + 1, xr - 1, yl + 1, ym);
            gen_conq(xm + 1, xr - 1, ym + 1, yr - 1);
        };
        gen_conq(1, N, 1, M);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= M; j ++) {
                if (mp[i][j] == ' ') {
                    mp[i][j] = "LRUD"[Rand() % 4];
                }
            }
        }
    }

    Q = 300000;
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= N; i ++) {
        mp[i][M + 1] = 0;
        fprintf(f, "%s\n", mp[i] + 1);
    }
    set<vector<int>> qs;
    for (int i = 1; i <= Q; i ++) {
        int x1, y1, x2, y2;
        do {
            x1 = Rand() % N + 1;
            y1 = Rand() % M + 1;
            x2 = Rand() % N + 1;
            y2 = Rand() % M + 1;
        } while (x1 == x2 && y1 == y2 || qs.count(vector<int>({x1, y1, x2, y2})));
        fprintf(f, "%d %d %d %d\n", x1, y1, x2, y2);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 1000, 0);
    gen_one(1000, 1, 0);
    gen_one(1000, 1000, 0);
    gen_one(1000, 1000, 1);
    gen_one(1000, 1000, 2);
    gen_one(1000, 1000, 3);




}