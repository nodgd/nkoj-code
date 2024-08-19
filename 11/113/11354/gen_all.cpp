#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11354);
int pid;
char fn[1000];

const int MAX_N = 100000 + 1000 + 5;

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int W = 1e4;
    static pair<int,int> e[MAX_N];
    set<pair<int,int>> es;

    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            x = i + 1;
            y = Rand() % i + 1;
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y || es.count(make_pair(x, y)));
        }
        e[i] = make_pair(x, y);
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
    }

    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + 1 + M, Rand);

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        int w = Rand() % (W + 1);
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d %d\n", p[x], p[y], w);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(300, 1300);
    gen_one(1e5, 1e5 - 1);
    gen_one(1e5, 1e5);
    gen_one(1e5, 1e5 + 20);
    gen_one(1e5, 1e5 + 200);
    gen_one(1e5, 1e5 + 1000);
    return 0;
}