#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;
mt19937 Rand;
int sid, pid;
char fn[1000];

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    printf("%s N=%d,Ty=%s\n", fn, N, Ty.c_str());

    static int d[MAX_N], fa[MAX_N];
    static pair<int,int> e[MAX_N];
    set<pair<int,int>> es;
    for (int i = 1; i <= N; i ++) fa[i] = d[i] = 0;
    if (Ty == "d3v1") {
        int n = Rand() % (N - 3) + 3;
        assert(3 <= n && n < N);
        fa[n + 1] = 1;
        for (int i = 1, x; i <= 7 && i <= N - n - 1; i ++) {
            do {
                x = Rand() % (N - n) + n + 1;
            } while (fa[x]);
            fa[x] = 1;
        }
        for (int i = 1; i <= N; i ++) {
            int x, y;
            if (i < n) {
                x = i, y = i + 1;
            } else if (i == n) {
                x = 1, y = n;
            } else {
                x = i, y = i - 1;
                if (fa[x] == 1) y = 1;
            }
            e[i] = make_pair(x, y);
        }
    } else {
        for (int i = 1; i <= N; i ++) {
            int x, y;
            if (i < N) {
                x = i + 1;
                if (Ty == "rand" || Ty == "cir3") {
                    do {
                        y = Rand() % (x - 1) + 1;
                    } while (d[y] >= 10);
                } else if (Ty == "high") {
                    y = x - 1 - Rand() % 10;
                    y = max(y, 1);
                } else if (Ty == "cirn") {
                    y = x - 1;
                }
                fa[x] = y;
            } else {
                if (Ty == "cirn") {
                    x = 1, y = N;
                } else if (Ty == "cir3") {
                    do {
                        x = Rand() % N + 1;
                        y = fa[fa[x]];
                    } while (!y || d[x] >= 10 || d[y] >= 10);
                } else {
                    do {
                        x = Rand() % N + 1;
                        y = Rand() % N + 1;
                    } while (x == y || es.count(make_pair(x, y)) || es.count(make_pair(y, x)) || d[x] >= 10 || d[y] >= 10);
                }
            }
            es.insert(make_pair(x, y));
            e[i] = make_pair(x, y);
            d[x] ++, d[y] ++;
        }
    }

    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i, d[i] = 0;
    // shuffle(p + 1, p + 1 + N, Rand);
    // shuffle(e + 1, e + 1 + N, Rand);
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() & 1) swap(x, y);
        assert(++ d[x] <= 10);
        assert(++ d[y] <= 10);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    fclose(f);
    int C3 = 0;
    for (int i = 1; i <= N; i ++) {
        C3 += d[i] >= 3;
    }
    if (sid == 3) assert(C3 == 0);
    if (sid == 4) assert(C3 == 1);

    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(12, "rand");
    gen_one(12, "cir3");
    gen_one(12, "cirn");

    sid = 2, pid = 0;
    gen_one(20, "rand");
    gen_one(20, "cir3");
    gen_one(20, "cirn");

    sid = 3, pid = 0;
    gen_one(3, "cirn");
    gen_one(2000, "cirn");
    gen_one(500000, "cirn");

    sid = 4, pid = 0;
    gen_one(4, "d3v1");
    gen_one(2000, "d3v1");
    gen_one(500000, "d3v1");

    sid = 5, pid = 0;
    gen_one(2000, "rand");
    gen_one(2000, "high");
    gen_one(2000, "cir3");
    gen_one(2000, "cirn");
    gen_one(2000, "d3v1");

    sid = 6, pid = 0;
    gen_one(500000, "rand");
    gen_one(500000, "high");
    gen_one(500000, "cir3");
    gen_one(500000, "cirn");
    gen_one(500000, "d3v1");

    return 0;
}