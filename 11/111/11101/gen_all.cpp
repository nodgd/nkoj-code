#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11101);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;


void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static int ax[MAX_N], ay[MAX_N], av[MAX_N];
    static int bx[MAX_N], by[MAX_N], bn;
    static int V = 1e9;

    set<pair<int,int>> as;
    if (Ty == "a=b") {
        for (int i = 1; i <= N; i ++) {
            ax[i] = i;
        }
        shuffle(ax + 1, ax + 1 + N, Rand);
        for (int i = 1; i <= N; i ++) {
            ay[i] = ax[i];
        }
    } else if (Ty == "ex3") {
        for (int i = 1; i <= N; i ++) {
            do {
                ax[i] = Rand() % N + 1;
                ay[i] = Rand() % 3 + 1;
                if (Rand() & 1) ay[i] = N + 1 - ay[i];
                if (Rand() & 1) swap(ax[i], ay[i]);
            } while (as.count(make_pair(ax[i], ay[i])));
            as.insert(make_pair(ax[i], ay[i]));
        }
    } else {
        bn = N / 10;
        if (N <= 10) bn = N;
        for (int i = 1; i <= bn; i ++) {
            bx[i] = Rand() % N + 1;
            by[i] = Rand() % N + 1;
        }
        int D = Ty == "ex1" ? 10 :
                Ty == "ex2" ? 200 :
                0;
        for (int i = 1; i <= N; i ++) {
            do {
                ax[i] = Rand() % N + 1;
                ay[i] = Rand() % N + 1;
                if (Rand() % 3) {
                    ax[i] = bx[Rand() % bn + 1];
                }
                if (Rand() % 3) {
                    ay[i] = by[Rand() % bn + 1];
                }
                if (Ty == "ex1" || Ty == "ex2") {
                    if (Rand() & 1) {
                        ay[i] = ax[i] + Rand() % D - Rand() % D;
                        ay[i] = min(max(ay[i], 1), N);
                    } else {
                        ax[i] = ay[i] + Rand() % D - Rand() % D;
                        ax[i] = min(max(ax[i], 1), N);
                    }
                }
            } while (as.count(make_pair(ax[i], ay[i])));
            as.insert(make_pair(ax[i], ay[i]));
        }
    }

    for (int i = 1; i <= N; i ++) {
        av[i] = Rand() % V + 1;
        if (i > 10 && Rand() % 5 == 0) {
            av[i] = av[Rand() % (i - 1) + 1];
        }
    }
    if (Ty == "ex2") {
        sort(av + 1, av + 1 + N);
        int t = 100;
        for (int i = 1; i + t - 1 <= N; i ++) {
            shuffle(av + i, av + i + t, Rand);
        }
    } else if (Ty == "ex3") {
        for (int i = 1; i <= N; i ++) {
            bx[i] = i;
            by[i] = av[i];
        }
        sort(bx + 1, bx + 1 + N, [&] (int i, int j) {
            return ax[i] < ax[j] || ax[i] == ax[j] && ay[i] < ay[j];
        });
        int t = 100;
        for (int i = 1; i + t - 1 <= N; i ++) {
            shuffle(bx + i, bx + i + t, Rand);
        }
        sort(by + 1, by + 1 + N);
        for (int i = 1; i <= N; i ++) {
            av[bx[i]] = by[i];
        }
    }

    set<pair<int,int>> ass;
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        assert(1 <= ax[i] && ax[i] <= N);
        assert(1 <= ay[i] && ay[i] <= N);
        assert(ass.count(make_pair(ax[i], ay[i])) == 0);
        ass.insert(make_pair(ax[i], ay[i]));
        fprintf(f, "%d %d %d\n", ax[i], ay[i], av[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);

    sprintf(fn, "zqs.exe < data/%d-%02d.in > zqs.out", sid, pid);
    system(fn);
    sprintf(fn, "fc zqs.out data\\%d-%02d.out", sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(3);
    
    sid = 2, pid = 0;
    gen_one(10);

    sid = 3, pid = 0;
    gen_one(50);

    sid = 4, pid = 0;
    gen_one(500);

    sid = 5, pid = 0;
    gen_one(3000);

    sid = 6, pid = 0;
    gen_one(2e5, "a=b");

    sid = 7, pid = 0;
    gen_one(2e5);
    gen_one(2e5, "ex1");
    gen_one(2e5, "ex2");
    gen_one(2e5, "ex3");
    return 0;
}