#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x6651);
int sid, pid;
char fn[1000];

const int MAX_N = 400000 + 5;
const int MAX_M = 1000000 + 5;

int N, M;
struct Edge {
    int x, y, z;
} e[MAX_M];

void gen_one(int N_, int M_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, M = M_;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            x = i + 1;
            y = x - 1 - Rand() % 10;
            y = max(y, 1);
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y);
        }
        e[i].x = x;
        e[i].y = y;
        e[i].z = Rand() & 1;
    }
    shuffle(e + 1, e + 1 + M, Rand);

    fprintf(f, "%d\n", sid);
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        assert(e[i].x != e[i].y);
        if (Rand() & 1) swap(e[i].x, e[i].y);
        fprintf(f, "%d %d %c\n", e[i].x, e[i].y, e[i].z ? 'D' : 'd');
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(8, 7);
    gen_one(8, 20);
    gen_one(8, 20);

    sid = 2, pid = 0;
    gen_one(15, 14);
    gen_one(15, 233);
    gen_one(15, 666);
    gen_one(15, 822);

    sid = 3, pid = 0;
    gen_one(1000, 999);
    gen_one(20000, 19999);
    gen_one(400000, 399999);

    sid = 4, pid = 0;
    gen_one(1000, 1000);
    gen_one(20000, 20000);
    gen_one(400000, 400000);

    sid = 5, pid = 0;
    gen_one(1064, 1111);
    gen_one(1064, 2333);
    gen_one(1064, 4444);
    gen_one(1064, 10000);

    sid = 6, pid = 0;
    gen_one(10, 1000000);
    gen_one(2333, 1000000);
    gen_one(400000, 1000000);
    return 0;
}