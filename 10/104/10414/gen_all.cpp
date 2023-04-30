#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(10414);
int sid, pid;
char fn[1000];

const int MAX_N = 2000 + 5;

int N, M;
pair<int,int> p[MAX_N];

void gen_one(int N_, int Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    M = N / 3 + Rand() % (N / 6);
    if (sid == 4) M = N;
    int X = 1e4;

    fprintf(f, "%d %d\n", N, M);
    set<pair<int,int>> sp;
    if (Ty == 1) {
        for (int i = 1; i <= N; i ++) {
            do {
                p[i].first = Rand() % (X << 1 | 1) - X;
                p[i].second = Rand() % (X << 1 | 1) - X;
            } while (sp.count(p[i]));
            sp.insert(p[i]);
        }
    } else {
        static int d[MAX_N];
        for (int i = 1; i <= N; i ++) d[i] = 0;
        for (int i = 1; i <= X * 2; i ++) {
            int j = Rand() % (N - 1) + 2;
            d[j] ++;
        }
        sort(d + 2, d + N + 1, greater<int>());
        p[1].first = -X;
        p[1].second = Rand() % (X << 1 | 1) - X;
        for (int i = 2; i <= N; i ++) {
            p[i].first = p[i - 1].first + d[i];
            p[i].second = p[i - 1].second;
        }
    }
    fprintf(f, "%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", p[i].first, p[i].second);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(50, 1);
    gen_one(50, 2);

    sid = 2, pid = 0;
    gen_one(200, 1);
    gen_one(200, 2);

    sid = 3, pid = 0;
    gen_one(700, 1);
    gen_one(700, 2);

    sid = 4, pid = 0;
    gen_one(2000, 1);
    gen_one(2000, 2);

    sid = 5, pid = 0;
    gen_one(2000, 1);
    gen_one(2000, 2);

    return 0;
}