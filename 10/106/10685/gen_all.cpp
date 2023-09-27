#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x106a);
int sid, pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 1000000 + 5;
const int dx[4] = {0, 1, 0, -1}, dy[4] = {1, 0, -1, 0};
const string opp[4] = {"right", "up", "left", "down"};

int ops[MAX_N], opd[MAX_N];
int opx[MAX_N], opy[MAX_N];
i64 opt[MAX_N], mp[MAX_N];
int fath[MAX_N];
vector<int> row[MAX_N], col[MAX_N];

inline void umax(i64 &a, i64 b) {
    a = a < b ? b : a;
}
int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

void gen_one(int N, int M, int K, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    printf("sid=%d,pid=%d, N=%d,M=%d,K=%d,Ty=%s\n", sid, pid, N, M, K, Ty.c_str());

    // 什么阴间玩意儿，n行m列，左下角(1,1)，右上角(n,m)
    // 总之坐标轴的x,y是反的，但是只和读入有关，读完就无关了
    // ops 0向右 1向上 2向左 3向下

    M = min(M, 1000000 / N);
    opx[0] = opy[0] = 1;
    for (int i = 1; i <= K; i ++) {
        do {
            ops[i] = Rand() % 10 == 0 ? Rand() % 4 : ops[i - 1] + Rand() % 2 * 2 - 1 & 3;
            if (M == 1) ops[i] |= 1;
            if (N == 1) ops[i] &= ~1;
            opd[i] = Rand() % (ops[i] & 1 ? N - 1 : M - 1) + 1;
            opx[i] = opx[i - 1] + dx[ops[i]] * opd[i];
            opy[i] = opy[i - 1] + dy[ops[i]] * opd[i];
        } while (opx[i] < 1 || opx[i] > N || opy[i] < 1 || opy[i] > M);
        opt[i] = opt[i - 1] + opd[i];
        // printf("i=%d, ops=%d, opd=%d, opx=%d, opy=%d\n", i, ops[i], opd[i], opx[i], opy[i]);
    }
    i64 T = Rand() % opt[K] + 1;
    if (Ty == "t=0") T = 0;
    if (Ty == "t=inf") T = opt[K] + 1;
    printf("    opt[K]=%lld, T=%lld\n", opt[K], T);

    // 然后要算每个格子最后一次被涂色的时间
    for (int i = 1; i <= N * M; i ++) mp[i] = -1;
    for (int x = 1; x <= N; x ++) row[x].clear();
    for (int y = 1; y <= M; y ++) col[y].clear();
    for (int i = 1; i <= K; i ++) {
        if (~ops[i] & 1) {
            row[opx[i]].push_back(i);
        } else {
            col[opy[i]].push_back(i);
        }
    }
    for (int x = 1; x <= N; x ++) {
        reverse(row[x].begin(), row[x].end());
        for (int y = 1; y <= M + 1; y ++) fath[y] = y;
        for (int i: row[x]) {
            int yl = opy[i - 1], yr = opy[i];
            i64 tl = opt[i - 1], dt = 1;
            if (ops[i] == 2) swap(yl, yr), tl = opt[i], dt = -1;
            for (int y = get_fath(yl); y <= yr; y = get_fath(y)) {
                umax(mp[(x - 1) * M + y], tl + (y - yl) * dt);
                fath[y] = y + 1;
            }
        }
    }
    for (int y = 1; y <= M; y ++) {
        reverse(col[y].begin(), col[y].end());
        for (int x = 1; x <= N + 1; x ++) fath[x] = x;
        for (int i: col[y]) {
            int xl = opx[i - 1], xr = opx[i];
            i64 tl = opt[i - 1], dt = 1;
            if (ops[i] == 3) swap(xl, xr), tl = opt[i], dt = -1;
            for (int x = get_fath(xl); x <= xr; x = get_fath(x)) {
                umax(mp[(x - 1) * M + y], tl + (x - xl) * dt);
                fath[x] = x + 1;
            }
        }
    }
    if (Ty == "bad") {
        for (int i = 1; i <= 2; i ++) {
            int x = Rand() % (N * M) + 1;
            mp[x] = 0 <= mp[x] && mp[x] < T ? -1 : 0;
        }
    }

    // 然后输出到文件
    fprintf(f, "%d %d %d\n", N, M, K);
    for (int x = N; x >= 1; x --) {
        for (int y = 1; y <= M; y ++) {
            i64 t = mp[(x - 1) * M + y];
            fprintf(f, "%c", t == -1 ? '.' : t < T ? '#' : '.');
        }
        fprintf(f, "\n");
    }
    for (int i = 1; i <= K; i ++) {
        fprintf(f, "%s %d\n", opp[ops[i]].c_str(), opd[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(20, 20, 3, "rand");
    gen_one(20, 20, 20, "rand");
    gen_one(20, 18, 20, "rand");
    gen_one(18, 20, 20, "rand");
    gen_one(20, 20, 20, "t=0");
    gen_one(20, 20, 20, "t=inf");
    gen_one(20, 20, 20, "bad");

    sid = 2, pid = 0;
    gen_one(200, 200, 5, "rand");
    gen_one(200, 200, 200, "rand");
    gen_one(200, 193, 200, "rand");
    gen_one(197, 200, 200, "rand");
    gen_one(200, 200, 200, "t=0");
    gen_one(200, 200, 200, "t=inf");
    gen_one(200, 200, 200, "bad");

    sid = 3, pid = 0;
    gen_one(1000, 1000, 3, "rand");
    gen_one(1000, 1000, 1000, "rand");
    gen_one(1000, 1898, 1000, "rand");
    gen_one(1962, 1000, 1000, "rand");
    gen_one(1000, 1000, 1000, "t=0");
    gen_one(1000, 1000, 1000, "t=inf");
    gen_one(1000, 1000, 1000, "bad");

    sid = 4, pid = 0;
    gen_one(   1e6, 1e6, 1e6, "rand");
    gen_one(   5e5, 1e6, 1e6, "rand");
    gen_one(114514, 1e6, 1e6, "rand");
    gen_one( 23333, 1e6, 1e6, "rand");
    gen_one(  2023, 1e6, 1e6, "rand");
    gen_one(   998, 1e6, 1e6, "rand");
    gen_one(   120, 1e6, 1e6, "rand");
    gen_one(    23, 1e6, 1e6, "rand");
    gen_one(     6, 1e6, 1e6, "rand");
    gen_one(     2, 1e6, 1e6, "rand");
    gen_one(     1, 1e6, 1e6, "rand");
    gen_one(1237, 1e6, 5, "rand");
    gen_one(1461, 1e6, 1e6, "t=0");
    gen_one( 891, 1e6, 1e6, "t=0");
    gen_one(1371, 1e6, 1e6, "t=inf");
    gen_one( 915, 1e6, 1e6, "t=inf");
    gen_one(1129, 1e6, 1e6, "bad");
    gen_one( 875, 1e6, 1e6, "bad");

    return 0;
}