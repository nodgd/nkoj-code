#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11378);
int sid, pid;
char fn[10000];

typedef long long i64;
const int MAX_N = 100000 + 5;

void gen_one(int N, int Q, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    static pair<int,int> e[MAX_N];
    for (int i = 2, j; i <= N; i ++) {
        if (pid == 1) {
            j = i >> 1;
            if (i > N * 0.25) j = i - 1;
            if (i > N * 0.50) j = i - 1 - Rand() % 10;
            if (i > N * 0.75) j = Rand() % (i - 1) + 1;
        } else if (pid == 2) {
            j = Rand() % (i - 1) + 1;
        } else if (pid == 3) {
            j = Rand() % 10;
        } else if (pid == 4) {
            j = i - 1;
        }
        j = min(max(j, 1), i - 1);
        e[i - 1] = make_pair(i, j);
    }

    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + N, Rand);

    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() % 2) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    set<i64> qs;
    auto q = [] (int u, int r, int v) -> i64{
        return (i64)u << 40 | (i64)r << 20 | v;
    };
    for (int i = 1; i <= Q; i ++) {
        int u, r, v;
        do {
            u = Rand() % N + 1;
            r = Rand() % N + 1;
            v = Rand() % N + 1;
            if (Ty == "A") r = v = 1;
            if (Ty == "B") r = 1;
            if (Ty == "C") r = v;
        } while (qs.count(q(u, r, v)));
        qs.insert(q(u, r, v));
        fprintf(f, "%d %d %d\n", u, r, v);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(100, 100);
    gen_one(100, 100);
    gen_one(100, 100);
    gen_one(100, 100);

    sid = 2, pid = 0;
    gen_one(500, 500);
    gen_one(500, 500);
    gen_one(500, 500);

    sid = 3, pid = 0;
    gen_one(4000, 4000);
    gen_one(4000, 4000);
    gen_one(4000, 4000);
    gen_one(4000, 4000);

    sid = 4, pid = 0;
    gen_one(5e4, 5e4, "A");
    
    sid = 5, pid = 0;
    gen_one(5e4, 7e4, "B");
    gen_one(5e4, 7e4, "B");

    sid = 6, pid = 0;
    gen_one(5e4, 7e4, "B");
    gen_one(5e4, 7e4, "B");

    sid = 7, pid = 0;
    gen_one(5e4, 1e5);
    gen_one(5e4, 1e5);
    gen_one(5e4, 1e5);
    gen_one(5e4, 1e5);
    return 0;
}