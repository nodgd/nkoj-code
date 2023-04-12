#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf1325f);
int pid;
char fn[2333];

const int MAX_N = 200000 + 5;

int N, M;
int p[MAX_N];
pair<int,int> e[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + 1 + M, Rand);
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        if (x == y) {
            printf("error: i=%d, x=%d,y=%d\n", i, x, y);
        }
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
        if (x > y) swap(x, y);
        assert(x != y);
        assert(!es.count(make_pair(x, y)));
        es.insert(make_pair(x, y));
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

void gen_bad(int N_) {
    N = N_;
    int Bs = sqrt(N);
    if (Bs * Bs == N) Bs --;
    int Bn = (N - 1) / Bs + 1;
    printf("N=%d, Bs=%d, Bn=%d\n", N, Bs, Bn);
    int E = 0;
    for (int k = 0; k < Bn; k ++) {
        int l1 = k * Bs + 1;
        int r1 = min(l1 + Bs - 1, N);
        int l2 = (k + 1) * Bs + 1;
        if (l2 > N) l2 = 1;
        int r2 = min(l2 + Bs - 1, N);
        // printf("[%d,%d]*[%d,%d]\n", l1, r1, l2, r2);
        E += (r1 - l1 + 1) * (r2 - l2 + 1);
    }
    static int ei[MAX_N];
    set<int> es;
    M = min(E, 200000);
    for (int i = 1, j; i <= M; i ++) {
        do {
            j = Rand() % E + 1;
        } while (es.count(j));
        ei[i] = j;
        es.insert(j);
    }
    sort(ei + 1, ei + 1 + M, greater<int>());

    for (int k = 0, p = 1; k < Bn; k ++) {
        int l1 = k * Bs + 1;
        int r1 = min(l1 + Bs - 1, N);
        int l2 = (k + 1) * Bs + 1;
        if (l2 > N) l2 = 1;
        int r2 = min(l2 + Bs - 1, N);
        for (int i = l1; i <= r1; i ++) {
            for (int j = l2; j <= r2; j ++) {
                if (p <= M && E == ei[p]) {
                    e[p ++] = make_pair(i, j);
                }
                E --;
            }
        }
    }
    gen_write();
}

void gen_rand(int N_) {
    N = N_;
    long long M_ = Rand() % (N * (N - 1ll) / 2 - (N - 1) + 1) + (N - 1);
    M = min(M_, 200000ll);
    printf("N=%d, M=%d\n", N, M);
    static int fath[MAX_N];
    for (int i = 1; i <= N; i ++) {
        fath[i] = i;
    }
    function<int(int)> get_fath = [&] (int i) {
        return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
    };
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (get_fath(x) == get_fath(y));
            fath[get_fath(x)] = get_fath(y);
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y || es.count(make_pair(x, y)));
        }
        es.insert(make_pair(x, y));
        es.insert(make_pair(y, x));
        e[i] = make_pair(x, y);
    }
    gen_write();
}

int main() {
    gen_bad(20);
    gen_bad(99);
    gen_bad(100);
    gen_bad(2500);
    gen_bad(316 * 316);
    gen_bad(100000);

    gen_rand(100);
    gen_rand(1000);
    gen_rand(2500);
    gen_rand(30000);
    gen_rand(100000);
    return 0;
}