#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11427);
int pid;
char fn[10000];

const int MAX_N = 100000 + 5;

void gen_one(int T, int N, int K, int Q) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int K_ = K;
        if (N == 5) K_ = Rand() % K + 1;
        fprintf(f, "%d %d %d\n", N, K_, Q);
        static pair<int,int> e[MAX_N];
        for (int i = 2, j; i <= N; i ++) {
            j = i >> 1;
            if (i > N * 0.35) j = i - 1;
            if (i > N * 0.50) j = Rand() % 3 + 1;
            if (i > N * 0.70) j = Rand() % (i - 1) + 1;
            if (N == 5) j = Rand() % (i - 1) + 1;
            e[i - 1] = make_pair(i, j);
        }
        shuffle(e + 1, e + N, Rand);
        static int p[MAX_N];
        for (int i = 1; i <= N; i ++) p[i] = i;
        if (N == 5) {
            shuffle(p + 1, p + 1 + N, Rand);
        } else {
            for (int i = 1; i <= 20; i ++) {
                int l, r;
                do {
                    l = Rand() % N + 1;
                    r = Rand() % N + 1;
                    if (l > r) swap(l, r);
                } while (r - l + 1 > N / 10);
                shuffle(p + l, p + r + 1, Rand);
            }
            for (int i = 1; i <= N / 20; i ++) {
                int l = Rand() % N + 1;
                int r = Rand() % N + 1;
                swap(p[l], p[r]);
            }
        }

        for (int i = 1; i < N; i ++) {
            int x = e[i].first, y = e[i].second;
            if (Rand() & 1) swap(x, y);
            fprintf(f, "%d %d\n", p[x], p[y]);
        }
        set<pair<int,int>> qs;
        for (int i = 1; i <= Q; i ++) {
            int l, r, d = Rand() % K + 1;
            do {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
                if (l > r) swap(l, r);
            } while ((r - l + 1ll) * d > N || qs.count(make_pair(l, r)));
            qs.insert(make_pair(l, r));
            fprintf(f, "%d %d\n", l, r);
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 1e5, 20, 5e5);
    gen_one(2, 1e5, 10, 2.5e5);
    gen_one(5, 1e5, 4, 1e5);
    gen_one(1e5, 5, 4, 5);
    return 0;
}