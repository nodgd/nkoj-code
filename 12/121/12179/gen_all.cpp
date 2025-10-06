#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf1648e);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int T, int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    int Z = 1e9;
    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int M = N_;
        int N = 0;
        for (int i = min(tid, 100); i >= 1; i --) {
            int n = N_ - Rand() % (N_ / 2);
            N = max(N, n);
        }
        assert(M >= N - 1);

        static pair<int,int> e[MAX_N];
        for (int ok = 0; !ok; ) {
            set<pair<int,int>> es;
            for (int i = 1; i <= M; i ++) {
                int x, y;
                if (i < N) {
                    x = i, y = i + 1;
                } else {
                    if (tid > 1 && tid == T) {
                        assert(N >= 3);
                        do {
                            x = Rand() % N + 1;
                            y = Rand() % N + 1;
                            if (x > y) swap(x, y);
                        } while ((x + y + (i == M)) % 2 == 0 || es.count(make_pair(x, y)));
                    } else {
                        do {
                            x = Rand() % N + 1;
                            y = Rand() % N + 1;
                            if (x > y) swap(x, y);
                        } while (x == y || es.count(make_pair(x, y)));
                    }
                }
                e[i] = make_pair(x, y);
                es.insert(e[i]);
            }

            static int fath[MAX_N], dis[MAX_N];
            function<int(int)> get_fath = [&] (int i) {
                if (fath[i] != i) {
                    int f = get_fath(fath[i]);
                    dis[i] ^= dis[fath[i]];
                    fath[i] = f;
                }
                return fath[i];
            };
            for (int i = 1; i <= N; i ++) {
                fath[i] = i, dis[i] = 0;
            }
            for (int i = 1; i <= M; i ++) {
                int x = e[i].first, y = e[i].second;
                int fx = get_fath(x), fy = get_fath(y);
                if (fx != fy) {
                    fath[fx] = fy;
                    dis[fx] = dis[x] ^ dis[y] ^ 1;
                } else {
                    ok |= dis[x] ^ dis[y] ^ 1;
                }
            }
        }

        static int p[MAX_N];
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(e + 1, e + 1 + M, Rand);
        shuffle(p + 1, p + 1 + N, Rand);
        fprintf(fin, "%d %d\n", N, M);
        for (int i = 1; i <= M; i ++) {
            int x = e[i].first, y = e[i].second;
            if (Rand() & 1) swap(x, y);
            int z = Rand() % Z + 1;
            fprintf(fin, "%d %d %d\n", p[x], p[y], z);
        }
    }

    fclose(fin);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10000, 20);
    gen_one(1000, 200);
    gen_one(100, 2000);
    gen_one(10, 20000);
    gen_one(1, 200000);
    return 0;
}