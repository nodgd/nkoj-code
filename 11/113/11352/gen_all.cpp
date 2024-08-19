#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11352);
int sid, pid;
char fn[1000];

const int MAX_N = 1e5;

void gen_one(int N_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(stderr, "%s\n", fn);

    int N = N_, M = 0;
    if (sid == 1 || sid >= 5) N *= 0.9;
    else if (sid == 4) N -= 20;

    static pair<int,int> e[MAX_N];
    static int fath[MAX_N], vis[MAX_N];
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.2) j = i - 1;
        if (i > N * 0.5) j = i - 1 - Rand() % 10;
        if (i > N * 0.8) j = Rand() % (i - 1) + 1;
        e[i - 1] = make_pair(i, j);
        fath[i] = j;
        vis[i] = 0;
    }
    M = N - 1;

    if (sid == 3) {
        int x = Rand() % (N / 5) + 1;
        int y = Rand() % (N / 5) + 1 + N / 2;
        assert(fath[y] != x);
        e[++ M] = make_pair(x, y);
    } else {
        int big = 0;
        int M_ = sid == 4 ? N + 20 : N_;
        while (M < M_) {
            int x = Rand() % (N - 1) + 2;
            vector<int> v;
            for (int y = x; y; y = fath[y]) {
                v.push_back(y);
                if (y == 1 || vis[y]) break;
            }
            int n = v.size() - 1;
            if (n < 2) continue;
            if (sid != 5 && big < 3 && n < N_ * 0.1 && Rand() % 50) continue;
            if (sid == 5) n = min(n, 20);
            if (n >= N_ * 0.1) big ++;
            int j = Rand() % (n - 1) + 2;
            fprintf(stderr, "sid=%d,pid=%d, M=%d,size=%d\n", sid, pid, M, j + 1);
            for (int i = 0; i < j; i ++) vis[v[i]] = 1;
            e[++ M] = make_pair(x, v[j]);
        }
    }

    int K = Rand() % (N_ / 4) + 1;
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + 1 + M, Rand);

    fprintf(f, "%d %d %d\n", N, M, K);
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second; 
        if (Rand() % 2) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    int seed = Rand() % 1000000000;
    fprintf(f, "%d\n", seed);

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);

    int ans = 0;
    sprintf(fn, "data/%d-%02d.out", sid, pid);
    f = fopen(fn, "r");
    fscanf(f, "%d", &ans);
    fclose(f);
    if (!ans) pid --, gen_one(N_);
}

int main() {
    sid = 1, pid = 0;
    gen_one(3500);

    sid = 2, pid = 0;
    gen_one(1e5);

    sid = 3, pid = 0;
    gen_one(1e5);

    sid = 4, pid = 0;
    gen_one(1e5);

    sid = 5, pid = 0;
    gen_one(1e5);

    sid = 6, pid = 0;
    gen_one(1e5);

    // sid = 7, pid = 0;
    // gen_one(5e6);
    return 0;
}