#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11398);
int sid, pid;
char fn[1000];

typedef long long i64;
typedef tuple<int,int,int> Edge;
const int MAX_N = 100000 + 5;

void gen_one(int N, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int Z = 1e9;
    if (Ty.back() == '1') Z = 1;

    static Edge e[MAX_N];
    static i64 D, dis[MAX_N];
    dis[1] = D = 0;
    for (int i = 2, j; i <= N; i ++) {
        j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (i > N * 0.50) j = i - 1 - Rand() % 10;
        if (i > N * 0.75) j = Rand() % (i - 1) + 1;
        if (Ty.front() == 'L') j = i - 1;
        int z = Rand() % Z + 1;
        e[i - 1] = make_tuple(i, j, z);
        dis[i] = dis[j] + z;
        D = max(D, dis[i]);
    }


    i64 K = Rand() % max(1ll, D / 50) + D / 50;
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    if (Ty.front() != 'L') {
        shuffle(p + 1, p + 1 + N, Rand);
        shuffle(e + 1, e + N, Rand);
    }

    fprintf(f, "%d %lld\n", N, K);
    for (int i = 1; i < N; i ++) {
        int x = get<0>(e[i]);
        int y = get<1>(e[i]);
        int z = get<2>(e[i]);
        if (Ty.front() != 'L' && Rand() % 2) swap(x, y);
        fprintf(f, "%d %d %d\n", p[x], p[y], z);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(10);

    sid = 2, pid = 0;
    gen_one(2000, "1");

    sid = 3, pid = 0;
    gen_one(2000);

    sid = 4, pid = 0;
    gen_one(1e5, "L1");

    sid = 5, pid = 0;
    gen_one(1e5, "L");

    sid = 6, pid = 0;
    gen_one(1e5, "1");

    sid = 7, pid = 0;
    gen_one(1e5);
    return 0;
}