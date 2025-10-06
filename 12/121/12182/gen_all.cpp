#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xCF1797F);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int T, int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = N_, Q = N_;
        int W = 1e6;
        int V = W / 10;
        V += Rand() % (W / 20);
        V -= Rand() % (W / 20);

        fprintf(fin, "%d %d\n", N, V);
        static pair<int,int> e[MAX_N];
        static int p[MAX_N];
        for (int i = 2, j; i <= N; i ++) {
            if (tid % 4 == 1) {
                j = i >> 1;
                if (i > N * 0.25) j = i - 1;
                if (i > N * 0.50) j = Rand() % min(5, i - 1) + 1;
                if (i > N * 0.75) j = Rand() % (i - 1) + 1;
            } else if (tid % 4 == 2) {
                j = i >> 1;
            } else if (tid % 4 == 3) {
                j = Rand() % 200 ? Rand() % (i - 1) + 1 : i - 1;
            } else {
                j = Rand() % (i - 1) + 1;
            }
            assert(1 <= j && j < i);
            e[i - 1] = make_pair(i, j);
        }
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(e + 1, e + N, Rand);
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 1; i < N; i ++) {
            int x = e[i].first, y = e[i].second;
            if (Rand() % 2) swap(x, y);
            int w = Rand() % W + 1;
            fprintf(fin, "%d %d %d\n", p[x], p[y], w);
        }

        int px = Rand();
        for (int i = 1; i <= N; i ++) {
            int py = Rand();
            fprintf(fin, "%d", py < px);
        }
        fprintf(fin, "\n");

        fprintf(fin, "%d\n", Q);
        set<pair<int,int>> qs;
        for (int i = 1; i <= Q; i ++) {
            int x, y;
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (qs.count(make_pair(x, y)));
            fprintf(fin, "%d %d\n", x, y);
        }
    }
    
    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10000, 10);
    gen_one(1000, 100);
    gen_one(100, 1000);
    gen_one(10, 10000);
    gen_one(1, 100000);
    return 0;
}