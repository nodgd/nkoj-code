#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(11206);
int pid;
char fn[1000];

void gen_one() {
    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int SN = 3e7;
    int MAX_N = 1e5;
    set<pair<int,long long>> ds;
    for (int i = 1; i <= 195; i ++) {
        for (long long j = 0; j <= i; j ++) {
            ds.insert(make_pair(i, j));
            SN -= i;
        }
    }
    for (int i = 1; i <= 20; i ++) {
        while (1) {
            int n = Rand() % MAX_N + 1;
            long long m = Rand() % (n * (n - 1ll) >> 1);
            if (m > n && !ds.count(make_pair(n, m))) {
                ds.insert(make_pair(n, m));
                SN -= n;
                break;
            }
        }
    }
    for (; SN >= MAX_N; ) {
        while (1) {
            int n = MAX_N - Rand() % 100;
            if (Rand() % 20 == 0) n = MAX_N;
            long long m = Rand() % n + 1;
            if (!ds.count(make_pair(n, m))) {
                ds.insert(make_pair(n, m));
                SN -= n;
                break;
            }
        }
    }

    int T = ds.size();
    fprintf(f, "%d\n", T);
    for (auto t: ds) {
        fprintf(f, "%d %lld\n", t.first, t.second);
    }
    fclose(f);
}

int main() {
    gen_one();
}