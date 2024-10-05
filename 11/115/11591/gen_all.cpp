#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1157c);
int sid, pid;
char fn[1000];

const int MAX_N = 500000 + 5;
const int MAX_M = 1000000 + 5;

void gen_one(int N, int M) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static pair<int,int> e[MAX_M];
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (sid == 3) {
            x = i, y = i + 1;
        } else {
            if (i < N) {
                y = i + 1;
                if (y <= N * 0.25) x = y >> 1;
                else if (y <= N * 0.50) x = y - 1;
                else if (y <= N * 0.75) x = y - 1 - Rand() % 10;
                else x = Rand() % (y - 1) + 1;
                x = max(min(x, y - 1), 1);
            } else {
                do {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                    if (x > y) swap(x, y);
                } while (x == y || es.count(make_pair(x, y)));
            }
        }
        if (x > y) swap(x, y);
        e[i] = make_pair(x, y);
        es.insert(e[i]);
    }

    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    if (sid != 3) {
        shuffle(p + 1, p + 1 + N, Rand);
        shuffle(e + 1, e + 1 + M, Rand);
        for (int i = 1; i <= M; i ++) {
            if (Rand() & 1) swap(e[i].first, e[i].second);
        }
    }

    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", p[e[i].first], p[e[i].second]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(2, 1);
    gen_one(3, 2);
    gen_one(3, 3);
    gen_one(10, 9);
    gen_one(10, 12);
    gen_one(10, 20);
    gen_one(10, 45);

    sid = 2, pid = 0;
    gen_one(20, 19);
    gen_one(20, 22);
    gen_one(20, 40);
    gen_one(20, 190);

    sid = 3, pid = 0;
    gen_one(100000, 99999);
    gen_one(500000, 499999);
    
    sid = 4, pid = 0;
    gen_one(100000, 99999);
    gen_one(500000, 499999);

    sid = 5, pid = 0;
    gen_one(100000, 100000);
    gen_one(500000, 500000);
    
    sid = 6, pid = 0;
    gen_one(500000, 500010);
    gen_one(500000, 500100);
    gen_one(500000, 1000000);
    return 0;
}