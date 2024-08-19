#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11085);
int sid, pid;
char fn[1000];

const int MAX_N = 100 + 5;

void gen_one(int N, int K, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    assert(Ty.size() == 2);

    static int M, p[MAX_N];
    static pair<int,int> edge[MAX_N * MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    M = 0;

    assert('1' <= Ty[0] && Ty[0] <= '6');
    assert('A' <= Ty[1] && Ty[1] <= 'D');
    if (Ty[0] == '1') {
        // 一棵随机的树
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            edge[++ M] = make_pair(p[i], p[j]);
        }
    } else if (Ty[0] == '2') {
        // 森林
        int pp = 233;
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            if (Rand() % 1000 < pp) {
                edge[++ M] = make_pair(p[i], p[j]);
            }
        }
    } else if (Ty[0] == '3') {
        // 一条链
        for (int i = 2; i <= N; i ++) {
            edge[++ M] = make_pair(p[i - 1], p[i]);
        }
    } else if (Ty[0] == '4') {
        // 菊花图
        for (int i = 2; i <= N; i ++) {
            edge[++ M] = make_pair(p[1], p[i]);
        }
    } else if (Ty[0] == '5' || Ty[0] == '6') {
        // 稀疏图 或者 稠密图
        int pp = Ty[0] == '5' ? 32 : 926;
        for (int i = 1; i <= N; i ++) {
            for (int j = i + 1; j <= N; j ++) {
                if (Rand() % 1000 < pp) {
                    edge[++ M] = make_pair(p[i], p[j]);
                }
            }
        }
    }


    static int fath[MAX_N], c1[MAX_N], c2[MAX_N];
    static vector<int> col[MAX_N];

    function<int(int)> get_fath = [&] (int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
        col[i].clear();
    }
    for (int i = 1; i <= M; i ++) {
        int x = edge[i].first, y = edge[i].second;
        fath[get_fath(x)] = get_fath(y);
    }
    int X = 0;
    if (Ty[1] == 'B') {
        // 随机一个X点，它连通块内没有这个目标颜色
        X = Rand() % N + 1;
        c2[X] = Rand() % K + 1;
        for (int i = 1; i <= N; i ++) {
            if (get_fath(i) != get_fath(X)) continue;
            for (; c1[i] == c2[X]; c1[i] = Rand() % K + 1);
        }
    } else if (Ty[1] == 'C' || Ty[1] == 'D') {
        // C: 初始颜色和目标颜色都是排列
        // D: 初始排列，目标颜色是单色
        assert(K >= N);
        for (int i = 1; i <= N; i ++) c1[i] = i;
        shuffle(c1 + 1, c1 + 1 + N, Rand);
    } else {
        for (int i = 1; i <= N; i ++) {
            c1[i] = Rand() % K + 1;
        }
    }
    for (int i = 1; i <= N; i ++) {
        col[get_fath(i)].push_back(c1[i]);
    }
    for (int i = 1; i <= N; i ++) {
        if (fath[i] != i) continue;
        sort(col[i].begin(), col[i].end());
        int n = unique(col[i].begin(), col[i].end()) - col[i].begin();
        col[i].resize(n);
    }

    if (Ty[1] == 'A' || Ty[1] == 'B') {
        // 在连通块内随机目标颜色
        for (int i = 1; i <= N; i ++) {
            if (i == X) continue;
            auto v = col[get_fath(i)];
            c2[i] = v[Rand() % (int)v.size()];
        }
    } else if (Ty[1] == 'C' || Ty[1] == 'D') {
        // 生成目标颜色
        for (int i = 1; i <= N; i ++) {
            if (fath[i] != i) continue;
            shuffle(col[i].begin(), col[i].end(), Rand);
        }
        for (int i = 1; i <= N; i ++) {
            auto &v = col[get_fath(i)];
            c2[i] = v.back();
            if (Ty[1] == 'C') v.pop_back();
        }
    }

    fprintf(f, "%d %d %d\n", N, M, K);
    for (int i = 1; i <= N; i ++) {
        assert(1 <= c1[i] && c1[i] <= K);
        fprintf(f, "%d%c", c1[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        assert(1 <= c2[i] && c2[i] <= K);
        fprintf(f, "%d%c", c2[i], i < N ? ' ' : '\n');
    }
    shuffle(edge + 1, edge + 1 + M, Rand);
    static int vis[MAX_N][MAX_N], vis_;
    vis_ ++;
    for (int i = 1; i <= M; i ++) {
        int x = edge[i].first, y = edge[i].second;
        assert(1 <= x && x <= N);
        assert(1 <= y && y <= N);
        assert(x != y);
        assert(vis[x][y] != vis_);
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
        vis[x][y] = vis[y][x] = vis_;
    }
    fclose(f);
}
void gen_extra(int N, int K) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    assert(K >= N);
    fprintf(f, "%d %d %d\n", N, N - 1, K);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", i, i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", N + 1 - i, i < N ? ' ' : '\n');
    }
    for (int i = 1; i < N; i ++) {
        fprintf(f, "%d %d\n", i, i + 1);
    }
    fclose(f);
}

int main() {
    int n, k;

    sid = 1, pid = 0;
    n = 20, k = 2;
    gen_one(n, k, "1A");
    gen_one(n, k, "2A");
    gen_one(n, k, "3A");
    gen_one(n, k, "4A");
    gen_one(n, k, "5A");
    gen_one(n, k, "6A");
    gen_one(n, k, "1B");
    gen_one(n, k, "2B");
    gen_one(n, k, "3B");
    gen_one(n, k, "4B");
    gen_one(n, k, "5B");
    gen_one(n, k, "6B");

    sid = 2, pid = 0;
    n = 100, k = 2;
    gen_one(n, k, "1A");
    gen_one(n, k, "2A");
    gen_one(n, k, "3A");
    gen_one(n, k, "4A");
    gen_one(n, k, "5A");
    gen_one(n, k, "6A");
    gen_one(n, k, "1B");
    gen_one(n, k, "2B");
    gen_one(n, k, "3B");
    gen_one(n, k, "4B");
    gen_one(n, k, "5B");
    gen_one(n, k, "6B");

    sid = 3, pid = 0;
    n = 100, k = 100;
    gen_one(n, k, "1A");
    gen_one(n, k, "2A");
    gen_one(n, k, "3A");
    gen_one(n, k, "4A");
    gen_one(n, k, "5A");
    gen_one(n, k, "6A");
    gen_one(n, k, "1B");
    gen_one(n, k, "2B");
    gen_one(n, k, "3B");
    gen_one(n, k, "4B");
    gen_one(n, k, "5B");
    gen_one(n, k, "6B");
    gen_one(n, k, "1C");
    gen_one(n, k, "2C");
    gen_one(n, k, "3C");
    gen_one(n, k, "4C");
    gen_one(n, k, "5C");
    gen_one(n, k, "6C");
    gen_one(n, k, "1D");
    gen_one(n, k, "2D");
    gen_one(n, k, "3D");
    gen_one(n, k, "4D");
    gen_one(n, k, "5D");
    gen_one(n, k, "6D");
    gen_one(n, k, "4C");
    gen_extra(n, k);
    return 0;
}