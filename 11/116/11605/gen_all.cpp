#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x11605);
int pid;
char fn[1000];

void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 30;
    static set<pair<int,int>> sd;
    static int vis[233];
    fprintf(f, "%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int n, m, m_, t;
        do {
            n = 0;
            for (int j = 1; j <= 8; j ++) {
                t = Rand() % (N_ - 1) + 2;
                n = max(n, t);
            }
            m_ = n * (n + 1) / 2;
            m = 0;
            for (int j = 1; j <= 5; j ++) {
                t = Rand() % (m_ - 1) + 2;
                m = max(m, t);
            }
            if (!vis[n]) m = m_;
        } while (sd.count(make_pair(n, m)));
        sd.insert(make_pair(n, m));
        fprintf(f, "%d %d\n", n, m);
        vis[n] = 1;
    }
    fclose(f);
    sprintf(fn, "cp spj_nkoj.cpp data/%d.out", pid);
    system(fn);
}

int main() {
    gen_one(5);//2345
    gen_one(7);
    gen_one(10);
    gen_one(30);
    gen_one(60);
    return 0;
}