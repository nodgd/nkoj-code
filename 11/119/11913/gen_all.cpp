#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11913);
int sid, pid;
char fn[1000];

const int MAX_N = 500000 + 5;
const int MAX_M = 1000000 + 5;

void gen_one(int N, int M) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    if (sid == 4 || sid == 5) M = N - 1;
    if (sid == 6) M = N;

    static pair<int,int> e[MAX_M];
    set<pair<int,int>> se;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < N) {
            y = i + 1;
            x = y - 1 - Rand() % 10;
            x = max(x, 1);
            if (Rand() % 1000 == 0) x = 1;
            if (sid == 4) x = y - 1;
        } else {
            int t = Rand() % 100 ? 100 : 10000;
            if (sid == 6) t = N - 1;
            do {
                x = Rand() % N + 1;
                y = x + 1 + Rand() % t;
            } while (y > N || se.count(make_pair(x, y)));
        }
        e[i] = make_pair(x, y);
        se.insert(e[i]);
    }

    static int p[MAX_N];
    if (sid != 4) {
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 1; i <= M; i ++) {
            int x = e[i].first, y = e[i].second;
            if (Rand() % 2) swap(x, y);
            e[i] = make_pair(p[x], p[y]);
        }
    }

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first, y = e[i].second;
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    sprintf(fn, "lyx.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1, 0);
    gen_one(2, 1);
    gen_one(3, 2);
    gen_one(3, 3);
    gen_one(8, 10);
    gen_one(8, 10);
    gen_one(8, 10);

    sid = 2, pid = 0;
    gen_one(16, 15);
    gen_one(16, 18);
    gen_one(16, 25);
    gen_one(16, 25);
    gen_one(16, 25);


    sid = 3, pid = 0;
    gen_one(3000, 2999);
    gen_one(3000, 3030);
    gen_one(3000, 5000);
    gen_one(3000, 5000);

    sid = 4, pid = 0;
    gen_one(5e5, 5e5 - 1);

    sid = 5, pid = 0;
    gen_one(5e5, 5e5 - 1);

    sid = 6, pid = 0;
    gen_one(5e5, 5e5);

    sid = 7, pid = 0;
    gen_one(5e5, 1e6);
}