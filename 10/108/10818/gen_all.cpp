#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x1081b);
int sid, pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 1000000 + 5;

void gen_one(int Q_, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    if (!sid) sprintf(fn, "data/monsters%d.in", pid);
    FILE *f = fopen(fn, "w");

    int Q = Q_;
    for (; Q > Q_ / 2 && Rand() % 3 == 0; Q --);
    
    int A = Q_ == 2000 ? 2000 : 1000000;
    i64 C = Ty == "sum" ? 2000 : 1000000;
    i64 S = 0;
    map<int,int> cnt;

    fprintf(f, "%d\n", Q);
    if (Ty == "k=1" || Ty == "k<=2") {
        for (int i = 1; i <= Q; i ++) {
            int op = Rand() % 17 + 1;
            if (S == 0) op = 1;
            if (i <= Q / 2 && op <= 4 || i > Q / 2 && op <= 6) {
                int x, y = Rand() % C + 1;
                do {
                    x = Rand() % A + 1;
                } while (cnt.count(x));
                fprintf(f, "%d %d %d\n", 1, x, y);
                if (cnt.count(x)) S -= cnt[x];
                cnt[x] = y, S += y;
            } else if (op <= 8) {
                int x;
                do {
                    x = Rand() % A + 1;
                    auto it = cnt.lower_bound(x);
                    x = it == cnt.end() ? -1 : it->first;
                } while (x == -1);
                fprintf(f, "%d %d %d\n", 1, x, 0);
                S -= cnt[x], cnt.erase(x);
            } else {
                i64 k = Rand() % 2 + 1;
                if (Ty == "k=1") k = 1;
                fprintf(f, "%d %lld\n", 2, k);
            }
        }
    } else if (Ty == "after") {
        int qm = Q / 2 - Rand() % (Q / 3) + Rand() % (Q / 3);
        for (int i = 1; i <= Q; i ++) {
            if (i <= qm) {
                int x, y = Rand() % C + 1;
                if (Rand() % 100 | i <= 10) {
                    do {
                        x = Rand() % A + 1;
                    } while (cnt.count(x));
                } else {
                    do {
                        x = Rand() % A + 1;
                        auto it = cnt.lower_bound(x);
                        x = it == cnt.end() ? -1 : it->first;
                    } while (x == -1);
                }
                fprintf(f, "%d %d %d\n", 1, x, y);
                if (cnt.count(x)) S -= cnt[x];
                cnt[x] = y, S += y;
            } else {
                i64 k = Rand() % S + 1;
                fprintf(f, "%d %lld\n", 2, k);
            }
        }
    } else {
        for (int i = 1; i <= Q; i ++) {
            int ty = Rand() % 17 + 1;
            if (S == 0) ty = 1;
            if (Ty == "sum" && S > C - 10 && ty <= 8) ty = 8;
            if (i <= Q / 2 && ty <= 6 || i > Q / 2 && ty <= 3) {
                int x, y;
                do {
                    x = Rand() % A + 1;
                } while (cnt.count(x));
                y = Rand() % C + 1;
                if (Ty == "sum") {
                    y = Rand() % min(C / 100, C - S + 1);
                    if (Rand() % 100) y = Rand() % (C - S + 1);
                }
                fprintf(f, "%d %d %d\n", 1, x, y);
                if (cnt.count(x)) S -= cnt[x];
                cnt[x] = y, S += y;
            } else if (ty <= 8) {
                int x;
                do {
                    x = Rand() % A + 1;
                    auto it = cnt.lower_bound(x);
                    x = it == cnt.end() ? -1 : it->first;
                } while (x == -1);
                fprintf(f, "%d %d %d\n", 1, x, 0);
                S -= cnt[x], cnt.erase(x);
            } else {
                i64 k = Rand() % S + 1;
                fprintf(f, "%d %lld\n", 2, k);
            }
        }
    }
    for (auto x: cnt) S -= x.second;
    assert(S == 0);

    fclose(f);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    if (!sid) sprintf(fn, "std.exe < data/monsters%d.in > data/monsters%d.ans", pid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(2000, "sum");
    gen_one(2000, "sum");
    gen_one(2000, "sum");
    gen_one(2000, "sum");
    gen_one(2000, "sum");

    sid = 2, pid = 0;
    gen_one(2000);
    gen_one(2000);
    gen_one(2000);
    gen_one(2000);
    gen_one(2000);

    sid = 3, pid = 0;
    gen_one(300000, "k=1");
    gen_one(300000, "k=1");

    sid = 4, pid = 0;
    gen_one(300000, "k<=2");
    gen_one(300000, "k<=2");

    sid = 5, pid = 0;
    gen_one(300000, "after");
    gen_one(300000, "after");

    sid = 6, pid = 0;
    gen_one(300000);
    gen_one(300000);

    sid = 0, pid = 2;
    gen_one(2000, "sum");
    gen_one(300000, "k=1");
    gen_one(300000, "k<=2");
    gen_one(300000, "after");

    return 0;
}