#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x112a);
int pid;
char fn[1000];

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int P = 998244353, Q = 8e4;
    Q = min(1ll * Q, N * (M + 1ll));
    if (pid >= 17) Q -= Q *  (20 - pid) / 8;
    auto is_prime = [] (int x) -> int {
        if (x < 2 || x > 2 && (~x & 1)) return 0;
        for (int i = 3; i * i <= x; i += 2) {
            if (x % i == 0) return 0;
        }
        return 1;
    };
    if (pid > 10 || (~pid & 1)) {
        do {
            P = Rand() >> 1;
        } while (P > 1e9 || P < 1e8 || !is_prime(P));
    }

    fprintf(f, "%d %d\n" , P, Q);
    vector<pair<int,int>> d;
    for (int n = 1; n <= N; n ++) {
        for (int m = 0; m <= M && m <= 100; m ++) {
            d.push_back(make_pair(n, m));
        }
    }
    fprintf(stderr, "pid=%d, d.size=%d, Q=%d\n", pid, (int)d.size(), Q);
    if (M < 1e9) {
        if (d.size() > Q) {
            shuffle(d.begin(), d.end(), Rand);
            d.resize(Q);
            sort(d.begin(), d.end());
        }
        assert(d.size() == Q);
        for (auto t: d) {
            fprintf(f, "%d %d\n", t.first, t.second);
        }
    } else {
        set<pair<int,int>> ds;
        for (auto t: d) ds.insert(t);
        for (int i = 0; i < Q; i ++) {
            if (i < d.size()) {
                fprintf(f, "%d %d\n", d[i].first, d[i].second);
            } else {
                int n, m;
                do {
                    n = max(Rand() % N + 1, Rand() % N + 1);
                    m = Rand() % (M + 1);
                } while (ds.count(make_pair(n, m)));
                fprintf(f, "%d %d\n", n, m);
            }
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_one(16, 16);
    gen_one(16, 16);
    gen_one(18, 18);
    gen_one(18, 18);
    gen_one(18, 1e9);
    gen_one(18, 1e9);
    gen_one(20, 20);
    gen_one(20, 20);
    gen_one(20, 1e9);
    gen_one(20, 1e9);
    
    gen_one(50, 100);
    gen_one(60, 100);
    gen_one(70, 100);
    gen_one(80, 100);
    gen_one(90, 100);
    gen_one(100, 100);
    gen_one(50, 1e9);
    gen_one(70, 1e9);
    gen_one(90, 1e9);
    gen_one(100, 1e9);

    return 0;
}