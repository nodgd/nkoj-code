#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1078d);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int N) {
    static int tr[2][10];
    if (pid == 0) {
        for (int r = 0; r < 2; r ++) {
            for (int i = 1; i <= 5; i ++) tr[0][i] = i - 1;
            shuffle(tr[0] + 1, tr[0] + 6, Rand);
        }
    }
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int Z = 1e9;
    static tuple<int,int,int> e[2][MAX_N];
    for (int r = 0; r < 2; r ++) {
        int ty = pid <= 5 ? tr[r][pid] : Rand() % 5;
        assert(0 <= ty && ty < 5);
        if (sid == 2 || sid == 3 && r == 1) ty = 4;
        static int fath[MAX_N];
        for (int i = 2; i <= N; i ++) {
            if (ty == 0) {
                if (i <= N * 0.3) fath[i] = i >> 1;
                else if (i <= N * 0.6) fath[i] = i - 1 - Rand() % 10;
                else fath[i] = Rand() % (i - 1) + 1;
            } else if (ty == 1) {
                if (Rand() % (N / 10) == 0) fath[i] = 1;
                else fath[i] = i - 1 - Rand() % 2;
            } else if (ty == 2) {
                if (i <= N * 0.2) fath[i] = i - 1;
                else if (i <= N * 0.4) fath[i] = i - 1 - Rand() % 50;
                else  fath[i] = i - N * 0.2;
            } else if (ty == 3) {
                if (i <= N * 0.4 && Rand() % 20) fath[i] = i >> 1;
                else if (i <= N * 0.4) fath[i] = i - 1 - Rand() % 10;
                else if (i <= N * 0.6) fath[i] = N * 0.4 - Rand() % 5;
                else if (i <= N * 0.8) fath[i] = N * 0.2 + Rand() % 5;
                else fath[i] = Rand() % 5 + 1;
            } else {
                fath[i] = i - 1;
            }
            fath[i] = min(max(fath[i], 1), i - 1);
        }
        static int p[MAX_N];
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 2; i <= N; i ++) {
            int x = p[i], y = p[fath[i]];
            int z = Rand() % Z + 1;
            if (Rand() & 1) swap(x, y);
            e[r][i - 1] = make_tuple(x, y, z);
        }
        shuffle(e[r] + 1, e[r] + N, Rand);
    }

    fprintf(f, "%d\n", N);
    for (int r = 0; r < 2; r ++) {
        for (int i = 1; i < N; i ++) {
            auto t = e[r][i];
            fprintf(f, "%d %d %d\n", get<0>(t), get<1>(t), get<2>(t));
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.ans", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1e3);
    gen_one(1e3);
    gen_one(1e3);
    gen_one(1e3);
    gen_one(1e3);
    gen_one(1e3);

    sid = 2, pid = 0;
    gen_one(1e5);
    gen_one(1e5);

    sid = 3, pid = 0;
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);

    sid = 4, pid = 0;
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);
    gen_one(1e5);

    return 0;
}