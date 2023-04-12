#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x103aaaa);
int sid, pid;
char fn[1000];

const int MAX_N = 5000 + 5;

int N;
pair<int,int> seg[MAX_N];

void gen_one(int N_, int Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    if (Ty == 1) {
        static int p[MAX_N << 1];
        for (int i = 1; i <= N << 1; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N * 2, Rand);
        for (int i = 1; i <= N; i ++) {
            int x = p[i * 2 - 1], y = p[i * 2];
            if (x > y) swap(x, y);
            seg[i] = make_pair(x, y);
        }
    } else if (Ty == 2) {
        static int fa[MAX_N], k;
        static vector<int> son[MAX_N];
        son[0].clear();
        for (int i = 1; i <= N; i ++) {
            fa[i] = Rand() % i;
            son[fa[i]].push_back(i);
            son[i].clear();
        }
        k = 0;
        function<void(int)> dfs = [&] (int u) {
            seg[u].first = k ++;
            for (int v: son[u]) dfs(v);
            seg[u].second = k ++;
        };
        dfs(0);
    } else if (Ty == 3) {
        static int p[MAX_N << 1];
        for (int i = 1; i <= N << 1; i ++) p[i] = i;
        for (int i = 1; i <= N << 1; i ++) {
            int r = min(i + (int)(Rand() % 10), N << 1);
            shuffle(p + i, p + r + 1, Rand);
        }
        for (int i = 1; i <= N << 1; i ++) {
            int j = p[i] + 1 >> 1;
            (p[i] & 1 ? seg[j].first : seg[j].second) = i;
        }
    } else {
        assert(0);
    }

    fprintf(f, "%d\n", N);
    shuffle(seg + 1, seg + 1 + N, Rand);
    static int vis[MAX_N << 1];
    for (int i = 1; i <= N << 1; i ++) vis[i] = 0;
    for (int i = 1; i <= N; i ++) {
        if (seg[i].first > seg[i].second) {
            swap(seg[i].first, seg[i].second);
        }
        fprintf(f, "%d %d\n", seg[i].first, seg[i].second);
        assert(1 <= seg[i].first && seg[i].second <= N * 2);
        assert(vis[seg[i].first] == 0);
        assert(vis[seg[i].second] == 0);
        vis[seg[i].first] = 1;
        vis[seg[i].second] = 1;
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}


int main() {
    sid = 1, pid = 0;
    gen_one(10, 1);
    gen_one(10, 1);
    gen_one(10, 2);
    gen_one(10, 3);
    gen_one(10, 3);

    sid = 2, pid = 0;
    gen_one(50, 1);
    gen_one(50, 1);
    gen_one(50, 2);
    gen_one(50, 3);
    gen_one(50, 3);

    sid = 3, pid = 0;
    gen_one(500, 1);
    gen_one(500, 1);
    gen_one(500, 1);
    gen_one(500, 2);
    gen_one(500, 3);
    gen_one(500, 3);
    gen_one(500, 3);

    sid = 4, pid = 0;
    gen_one(5000, 1);
    gen_one(5000, 1);
    gen_one(5000, 1);
    gen_one(5000, 2);
    gen_one(5000, 3);
    gen_one(5000, 3);
    gen_one(5000, 3);

    return 0;
}