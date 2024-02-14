#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x20233601);
int pid;
char fn[10000];

const int MAX_N = 60 + 5;
const int MAX_M = 1800 + 5;
const int INF32 = 1e9;

void gen_sample3() {
    FILE *f = fopen("sample3.in", "w");
    
    int N = 20;
    int M = 20;
    int Q = 100;
    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i == 1) x = 2, y = 3;
        else if (i == 2) x = N, y = N - 3;
        else x = i, y = i - 2;
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    for (int i = 1; i <= Q; i ++) {
        int x, y, k;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
        } while (x == y);
        k = Rand() % (N / 2) + 1;
        if (i == 1) x = 1, y = 19, k = 8;
        if (i == 2) x = 1, y = 19, k = 7;
        if (i == 3) x = 1, y = 19, k = 6;
        if (i == 4) x = 1, y = 19, k = 5;
        if (i == 5) x = 1, y = 19, k = 4;
        if (i == 6) x = 1, y = 19, k = 3;
        fprintf(f, "%d %d %d\n", x, y, k);
    }
    fclose(f);
    sprintf(fn, "my-1.exe < sample3.in > sample3.ans", pid, pid);
    system(fn);
}

void gen_one(int N_, int Q_, string Ty = "") {
    if (pid <= 10) {
        sprintf(fn, "data/%d.in", ++ pid);
    } else {
        sprintf(fn, "sample%d.in", ++ pid - 100);
    }
    FILE *f = fopen(fn, "w");

    int N = N_;
    int Q = Q_;
    static int M;
    static pair<int,int> e[MAX_M];
    static int edge[MAX_N][MAX_N];
    static int vt[MAX_N];
    M = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            edge[i][j] = 0;
        }
    }
    auto add_edge = [&] (int x, int y) {
        assert(x != y);
        assert(edge[x][y] == 0);
        assert(edge[y][x] == 0);
        e[++ M] = make_pair(x, y);
        edge[x][y] = edge[y][x] = 1;
    };
    if (N <= 20) {
        // N太小了，开摆！奇数和偶数，各拿一个单挂，其他成链
        vector<int> v0, v1;
        v0.clear();
        v1.clear();
        for (int i = 1; i <= N; i ++) {
            (i & 1 ? v1 : v0).push_back(i);
        }
        shuffle(v0.begin(), v0.end(), Rand);
        shuffle(v1.begin(), v1.end(), Rand);
        for (int i = 1; i + 1 < N / 2; i ++) {
            add_edge(v0[i], v0[i + 1]);
            add_edge(v1[i], v1[i + 1]);
        }
        add_edge(v0[1], v1[1]);
        add_edge(v0.back(), v1.back());
        if (1) {
            int x;
            do {
                x = Rand() % N + 1;
            } while ((~x & 1) || x == v0[0] || x == v1[0]);
            add_edge(v0[0], x);
            do {
                x = Rand() % N + 1;
            } while ((x & 1) || x == v0[0] || x == v1[0]);
            add_edge(v1[0], x);
        }
    } else if (Ty == "kmax") {
        // 所有偶数构成二分图，所有奇数单挂在二分图的其中一组点上
        for (int i = 1; i <= N; i ++) {
            vt[i] = i & 1 ? 1 : Rand() % 2 + 2;
        }
        for (int i = 2; i <= N; i += 2) {
            for (int j = i + 2; j <= N; j += 2) {
                if (vt[i] != vt[j] && Rand() % 3 != 0) {
                    add_edge(i, j);
                }
            }
        }
        for (int i = 1, j; i <= N; i += 2) {
            do {
                j = Rand() % (N / 2) + 2;
            } while (vt[j] != 2);
            add_edge(i, j);
        }
    } else {
        // 随机选1/3的点[vt=1]，随机连成一坨比较密集的
        // 剩下的偶数，一半连成二分图[vt=2]，剩下一半连成长链挂在这个二分图上[vt=3]
        // 剩下的奇数，1/3用来单挂[vt=4]，2/3连成长链[vt=5]，两端都挂在偶数的长链上
        for (int i = 1; i <= N; i ++) {
            vt[i] = 0;
        }
        for (int i = 1, j; i <= N / 3; i ++) {
            do {
                j = Rand() % N + 1;
            } while ((i & 1) != (j & 1) && vt[j]);
            vt[j] = 1;
        }
        for (int i = 1, j; i <= N / 6; i ++) {
            do {
                j = Rand() % N + 1;
            } while ((j & 1) || vt[j]);
            vt[j] = 2;
        }
        for (int i = 1, j; i <= (N + 8) / 9; i ++) {
            do {
                j = Rand() % N + 1;
            } while ((~j & 1) || vt[j]);
            vt[j] = 4;
        }
        for (int i = 1; i <= N; i ++) {
            if ((~i & 1) && !vt[i]) {
                vt[i] = 3;
            }
            if ((i & 1) && !vt[i]) {
                vt[i] = 5;
            }
        }
        vector<int> ver;
        // vt=1
        ver.clear();
        for (int i = 1; i <= N; i ++) {
            if (vt[i] == 1) {
                ver.push_back(i);
            }
        }
        shuffle(ver.begin(), ver.end(), Rand);
        for (int i = 1, n = (int)ver.size(); i < n; i ++) {
            int km = pow(i, 0.3);
            for (int k = 0, j; k < km; k ++) {
                do {
                    j = Rand() % i;
                } while (edge[ver[i]][ver[j]]);
                add_edge(ver[i], ver[j]);
            }
        }
        // vt=2
        ver.clear();
        for (int i = 1; i <= N; i ++) {
            if (vt[i] == 2) {
                ver.push_back(i);
                assert(~i & 1);
            }
        }
        shuffle(ver.begin(), ver.end(), Rand);
        for (int i = 0, n = (int)ver.size(); i < n / 2; i ++) {
            for (int j = n / 2; j < n; j ++) {
                if (Rand() % 3 == 0) {
                    add_edge(ver[i], ver[j]);
                }
            }
        }
        // vt=3
        ver.clear();
        for (int i = 0; i <= N; i ++) {
            if (vt[i] == 3) {
                ver.push_back(i);
                assert(~i & 1);
            }
        }
        shuffle(ver.begin(), ver.end(), Rand);
        for (int i = 0, n = (int)ver.size(); i + 1 < n; i ++) {
            add_edge(ver[i], ver[i + 1]);
        }
        int v3back = ver.back();
        if (1) {
            int x;
            do {
                x = Rand() % N + 1;
            } while (vt[x] != 1 || (~x & 1));
            add_edge(x, ver.front());
        }
        // vt=5
        ver.clear();
        for (int i = 0; i <= N; i ++) {
            if (vt[i] == 5) {
                ver.push_back(i);
                assert(i & 1);
            }
        }
        shuffle(ver.begin(), ver.end(), Rand);
        for (int i = 0, n = (int)ver.size(); i + 1 < n; i ++) {
            add_edge(ver[i], ver[i + 1]);
        }
        int v5back = ver.back();
        if (1) {
            int x;
            do {
                x = Rand() % N + 1;
            } while (vt[x] != 1 || (~x & 1));
            add_edge(x, ver.front());
        }
        add_edge(v3back, v5back);
        // vt=4
        for (int i = 1, j; i <= N; i ++) {
            if (vt[i] != 4) continue;
            do {
                j = Rand() % N + 1;
            } while (vt[j] == 4);
            add_edge(i, j);
        }
    }
    // 如果不连通，那就再加少量的桥边
    static int fath[MAX_N];
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    function<int(int)> get_fath = [&] (int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };
    int bcnt = N;
    for (int i = 1; i <= M; i ++) {
        int x = get_fath(e[i].first);
        int y = get_fath(e[i].second);
        if (x != y) {
            bcnt --;
            fath[x] =y;
        }
    }
    for (; bcnt > 1; )  {
        int x = Rand() % N + 1;
        int y = Rand() % N + 1;
        int fx = get_fath(x);
        int fy = get_fath(y);
        if (fx != fy) {
            bcnt --;
            fath[fx] = fy;
            add_edge(x, y);
        }
    }
    shuffle(e + 1, e + 1 + M, Rand);
    
    // 算出两点之间的边数，尽量少买（0张或者1张）通行证最少多少天，
    static int d[MAX_N][MAX_N], g[2][MAX_N][MAX_N];
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            d[x][y] = INF32;
            g[0][x][y] = INF32;
            g[1][x][y] = INF32;
        }
        d[x][x] = 0;
        g[0][x][x] = 0;
        g[1][x][x] = 0;
    }
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        d[x][y] = d[y][x] = 1;
    }
    for (int k = 1; k <= N; k ++) {
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                d[x][y] = min(d[x][y], d[x][k] + d[k][y]);
            }
        }
    }
    for (int x = 1; x <= N; x ++) {
        for (int y = 1; y <= N; y ++) {
            if (x == y) continue;
            if (d[x][y] == 1 + (~x & 1)) g[0][x][y] = 1;
        }
    }
    for (int k = 1; k <= N; k ++) {
        for (int x = 1; x <= N; x ++) {
            for (int y = 1; y <= N; y ++) {
                g[0][x][y] = min(g[0][x][y], g[0][x][k] + g[0][k][y]);
            }
        }
    }
    for (int j = 1; j <= N; j ++) {
        for (int k = 1; k <= N; k ++) {
            if (d[j][k] <= 3) {
                for (int x = 1; x <= N; x ++) {
                    for (int y = 1; y <= N; y ++) {
                        g[1][x][y] = min(g[1][x][y], g[0][x][j] + 1 + g[0][k][y]);
                    }
                }
            }
        }
    }

    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    set<pair<pair<int,int>,int>> qs;
    int flag = 0;
    int Kmax = 1e9;
    for (int i = 1; i <= Q; i ++) {
        int x, y, k, r;
        for (r = 1; r <= 1e6; r ++) {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
            if (x == y) continue;
            if (k == N) k = Rand() % Kmax + 1;
            int km = g[0][x][y] < INF32 ? g[0][x][y] : g[1][x][y];
            k = Rand() % (km + 2) + 1;
            if (Ty == "kmax") k = 1e9;
            int kk = k > km ? km : k * 3 < d[x][y] ? 0 : k;
            flag |= r == 1e6;
            if (flag) break;
            auto tmp = make_pair(make_pair(x, y), kk);
            if (!qs.count(tmp)) break;
        }
        fprintf(f, "%d %d %d\n", x, y, k);
    }
    fclose(f);
    fprintf(stderr, "pid=%d, fclose\n", pid);

    if (pid <= 10) {
        sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    } else {
        sprintf(fn, "my-1.exe < sample%d.in > sample%d.ans", pid - 100, pid - 100);
    }
    system(fn);
}

int main() {
    gen_sample3();

    gen_one(8, 10);
    gen_one(8, 10);
    gen_one(18, 100);
    gen_one(20, 100);
    gen_one(20, 100);

    gen_one(60, 100);
    gen_one(60, 1e5, "kmax");
    gen_one(60, 1e5, "kmax");
    gen_one(60, 1e5);
    gen_one(60, 1e5);

    pid = 103;
    gen_one(60, 100);// sample4
    return 0;
}