#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(202307104);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N;
pair<int,int> s[MAX_N];

void gen_one(string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    set<int> S;
    if (Ty == "500") {
        int B = 1e9;
        N = 500 - Rand() % 200;
        for (int i = 1; i <= N; i ++) {
            int a, b;
            do {
                a = Rand() % 500 + 501;
            } while (S.count(a));
            S.insert(a);
            b = Rand() % B + 1;
            s[i] = make_pair(a, b);
        }
    } else if (Ty == "=i=2") {
        do {
            N = 100000 - Rand() % 20000;
        } while (N % 3 != pid % 3);
        for (int i = 1; i <= N; i ++) {
            s[i] = make_pair(i, 2);
        }
    } else if (Ty == "=2") {
        int A = 1e9;
        do {
            N = 100000 - Rand() % 20000;
        } while (N % 3 != pid % 3);
        for (int i = 1; i <= N; i ++) {
            int a;
            do {
                if (i <= N * 0.8) {
                    a = Rand() % A + 1;
                } else {
                    a = Rand() % (A / 10000) + 1;
                }
            } while (S.count(a));
            S.insert(a);
            s[i] = make_pair(a, 2);
        }
    } else {
        int A = 1e9;
        int B = Ty == "<=2" ? 2 : 3;
        N = 1e5;
        static int w[MAX_N];
        for (int i = 1; i <= N; i ++) {
            while (1) {
                w[i] = Rand() % (A / 2);
                if (S.count(w[i])) continue;
                if (B == 2) {
                    if (S.count(w[i] >> 1)) continue;
                    if (S.count(w[i] << 1)) continue;
                    if (S.count(w[i] << 1 | 1)) continue;
                }
                break;
            }
            S.insert(w[i]);
        }
        sort(w + 1, w + 1 + N, greater<int>());
        map<int,int> c;
        for (int i = 1; i <= N; ) {
            if (i == N || Rand() % 4 == 0) {
                c[w[i] << 1 | (Rand() & 1)] += 1, i ++;
            } else {
                c[w[i]] += 2, i ++;
                c[w[i] << 1 | (Rand() & 1)] += 1, i ++;
            }
        }
        N = 0;
        for (auto t: c) {
            assert(t.second <= B);
            s[++ N] = t;
        }
        if (Ty == "") B = 1e9;
        for (int i = 1; i <= N * 0.2; i ++) {
            if (Rand() % 5) {
                int a;
                do {
                    a = Rand() % (A / 10000) + 1;
                } while (c.count(a));
                s[i].first = a;
                s[i].second = Rand() % B + 1;
                c[a] = s[i].second;
            }
        }
        c.clear();
    }
    S.clear();

    fprintf(f, "%d\n", N);
    shuffle(s + 1, s + 1 + N, Rand);
    sort(s + 1, s + 1 + N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", s[i].first, s[i].second);
        if (S.count(s[i].first)) {
            fprintf(stderr, "ERROR: pid=%d, S.count\n", pid);
            exit(0);
        }
        S.insert(s[i].first);
    }

    fclose(f);
    sprintf(fn, "my-1.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one("500");
    gen_one("500");
    gen_one("500");

    gen_one("=i=2");
    gen_one("=i=2");
    gen_one("=i=2");

    gen_one("=2");
    gen_one("=2");
    gen_one("=2");

    gen_one("<=2");
    gen_one("<=2");
    gen_one("<=2");

    gen_one("<=3");
    gen_one("<=3");
    gen_one("<=3");
    gen_one("<=3");

    gen_one("");
    gen_one("");
    gen_one("");
    gen_one("");
    return 0;
}