#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(101);
int sid, pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 100000 + 5;

int T, N;
int f[MAX_N][3], g[MAX_N][3];

void gen_one_rand(int ty) {
    if (ty == 1 || ty == 3) {
        for (int i = 1; i <= N; i ++) {
            for (int j = 0; j < 3; j ++) {
                do {
                    f[i][j] = Rand() % (3 * N + 1);
                } while (ty == 3 && f[i][j] % 3);
            }
        }
    } else if (ty == 2 || ty == 4) {
        static int ff[MAX_N];
        for (int i = 1; i <= N; i ++) {
            do {
                ff[i] = Rand() % (3 * N + 1);
            } while (ty == 4 && ff[i] % 3);
        }
        for (int j = 0; j < 3; j ++) {
            shuffle(ff + 1, ff + 1 + N, Rand);
            for (int i = 1; i <= N; i ++) {
                f[i][j] = ff[i];
            }
        }
    }
}
void gen_one_good() {
    vector<int> m, p;
    int sum = N;
    if (N > 1e3 && Rand() % 20) {
        int t = Rand() % 500 + 500;
        m.push_back(t);
        sum -= t;
    }
    while (sum >= 10) {
        int t = Rand() % 10 + 1;
        m.push_back(t);
        sum -= t;
    }
    for (int j = 0; j < 3; j ++) {
        p.clear();
        for (int i = 1; i <= N; i ++) {
            f[i][j] = 0;
            p.push_back(i);
        }
        shuffle(p.begin(), p.end(), Rand);
        for (int t: m) {
            for (int i = 1; i <= t; i ++) {
                f[p.back()][j] = t * 3;
                p.pop_back();
            }
        }
    }
}
void gen_one_bad() {
    gen_one_good();
    int t = Rand() % min(N, 10) * 3;
    int i = Rand() % N + 1;
    int j = Rand() % 3;
    f[i][j] = t;
}
void gen_one_calc() {
    static int vis[MAX_N][3], vis_, dis[MAX_N][3];
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            g[i][j] = Rand() % N + 1;
            f[i][j] = 0;
            vis[i][j] = 0;
        }
    }
    function<void(int,int,int)> go = [&] (int i, int j, int d) {
        if (!vis[i][j]) {
            vis[i][j] = vis_;
            dis[i][j] = d;
            go(g[i][j], j < 2 ? j + 1 : 0, d + 1);
        } else if (vis[i][j] == vis_) {
            int t = d - dis[i][j], ii = i, jj = j;
            do {
                f[ii][jj] = t;
                ii = g[ii][jj];
                jj = jj < 2 ? jj + 1 : 0;
            } while (ii != i || jj != j);
        }
    };
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < 3; j ++) {
            if (!vis[i][j]) {
                vis_ ++;
                go(i, j, 0);
            }
        }
    }
}

void gen_one_few() {
    for (int i = 1; i <= N; i ++) {
        f[i][0] = f[i][1] = f[i][2] = 0;
    }
    for (int j = 0; j < 3; j ++) {
        int i = Rand() % N + 1;
        f[i][j] = 3;
    }
}

void gen_one_write() {
    assert(T == 1);
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");
    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        fprintf(fin, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(fin, "%d %d %d\n", f[i][0], f[i][1], f[i][2]);
        }
    }
    fclose(fin);

    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void gen_sub_1() {
    const i64 P = (i64)(1e18) - 33, B = 23;
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    N = 3;
    int T = 100000 / N;
    fprintf(fin, "%d\n", T);
    set<long long> s;
    for (int tid = 1; tid <= T; tid ++) {
        while (1) {
            int ty = Rand() % 100;
            if (ty < 1) {
                gen_one_rand(1);
            } else if (ty < 3) {
                gen_one_rand(3);
            } else if (ty < 5) {
                gen_one_rand(2);
            } else if (ty < 9) {
                gen_one_rand(4);
            } else if (ty < 20) {
                gen_one_bad();
            } else if (ty < 25) {
                gen_one_few();
            } else if (ty < 60) {
                gen_one_calc();
            } else {
                gen_one_good();
            }
            i64 hash = 0;
            for (int i = 1; i <= N; i ++) {
                for (int j = 0; j < 3; j ++) {
                    hash = ((__int128_t)hash * B + f[i][j]) % P;
                }
            }
            if (s.count(hash)) continue;
            s.insert(hash);
            break;
        }

        fprintf(fin, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(fin, "%d %d %d\n", f[i][0], f[i][1], f[i][2]);
        }
    }
    fclose(fin);

    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

void gen_sub_2() {
    auto check = [] () {
        for (int i = 1; i <= N; i ++) {
            for (int j = 0; j < 3; j ++) {
                if (f[i][j] == 0) {
                    return false;
                }
            }
        }
        return true;
    };

    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");
    T = 100, N = 1000;
    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int ty = Rand() % 30;
        do {
            if (ty < 4) {
                gen_one_rand(ty + 1);
            } else if (ty < 10) {
                gen_one_bad();
            } else {
                gen_one_good();
            }
        } while (!check());
        fprintf(fin, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(fin, "%d %d %d\n", f[i][0], f[i][1], f[i][2]);
        }
    }
    fclose(fin);
    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);


    T = 1, N = 1e5;
    for (int i = 1; i <= 4; i ++) {
        do {
            gen_one_rand(i);
        } while (!check());
        gen_one_write();
    }
    for (int i = 1; i <= 3; i ++) {
        do {
            gen_one_bad();
        } while (!check());
        gen_one_write();
    }
    for (int i = 1; i <= 5; i ++) {
        do {
            gen_one_good();
        } while (!check());
        gen_one_write();
    }
}

void gen_sub_3() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");
    T = 100, N = 1000;
    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int ty = Rand() % 10;
        if (ty < 6) {
            gen_one_good();
        } else {
            gen_one_calc();
        }
        fprintf(fin, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(fin, "%d %d %d\n", f[i][0], f[i][1], f[i][2]);
        }
    }
    fclose(fin);
    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);


    T = 1, N = 1e5;
    for (int i = 1; i <= 2; i ++) {
        gen_one_few();
        gen_one_write();
    }
    for (int i = 1; i <= 4; i ++) {
        gen_one_good();
        gen_one_write();
    }
    for (int i = 1; i <= 4; i ++) {
        gen_one_calc();
        gen_one_write();
    }
}

void gen_sub_4() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");
    T = 100, N = 1000;
    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int ty = Rand() % 100;
        if (ty < 1) {
            gen_one_rand(1);
        } else if (ty < 3) {
            gen_one_rand(3);
        } else if (ty < 5) {
            gen_one_rand(2);
        } else if (ty < 9) {
            gen_one_rand(4);
        } else if (ty < 20) {
            gen_one_bad();
        } else if (ty < 60) {
            gen_one_calc();
        } else {
            gen_one_good();
        }
        fprintf(fin, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(fin, "%d %d %d\n", f[i][0], f[i][1], f[i][2]);
        }
    }
    fclose(fin);
    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);


    T = 1, N = 1e5;
    for (int i = 1; i <= 4; i ++) {
        gen_one_rand(i);
        gen_one_write();
    }
    for (int i = 1; i <= 2; i ++) {
        gen_one_bad();
        gen_one_write();
    }
    for (int i = 1; i <= 2; i ++) {
        gen_one_few();
        gen_one_write();
    }
    for (int i = 1; i <= 3; i ++) {
        gen_one_good();
        gen_one_write();
    }
    for (int i = 1; i <= 3; i ++) {
        gen_one_calc();
        gen_one_write();
    }
}

int main() {
    sid = 1, pid = 0;
    gen_sub_1();

    sid = 2, pid = 0;
    gen_sub_2();

    sid = 3, pid = 0;
    gen_sub_3();

    sid = 4, pid = 0;
    gen_sub_4();
    return 0;
}