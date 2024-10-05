#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11621);
int pid;
char fn[1000];

const int MAX_M = 10000 + 5;

struct Query {
    int l, r, v;
    bool operator < (const Query &t) const {
        return l < t.l || l == t.l && r < t.r;
    }
} q[MAX_M];

void gen_one(int N_, int M_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 10000 / max(N_, M_);
    int V = 1e9;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = N_, M = M_;
        if (N_ == 10 && M_ == 10) {
            N = Rand() % (N_ - 1) + 2;
            M = Rand() % min(M_, N * (N - 1) >> 1) + 1;
        }
        set<Query> sq;
        for (int i = 1; i <= M; i ++) {
            do {
                q[i].l = Rand() % N + 1;
                q[i].r = Rand() % N + 1;
                q[i].v = Rand() % V + 1;
            } while (q[i].l >= q[i].r || sq.count(q[i]));
            sq.insert(q[i]);
        }
        shuffle(q + 1, q + 1 + M, Rand);

        fprintf(f, "%d %d\n", N, M);
        for (int i = 1; i <= M; i ++) {
            fprintf(f, "%d %d %d\n", q[i].l, q[i].r, q[i].v);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10, 10);
    gen_one(100, 100);
    gen_one(100, 4950);
    gen_one(1000, 10000);
    gen_one(10000, 10000);
    return 0;
}