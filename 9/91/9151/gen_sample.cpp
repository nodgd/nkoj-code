#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(9151);
char fn[1000];

const int MAX_N = 3e7;

void gen_one(string fname, int N, int M) {
    static int a[MAX_N], vis[MAX_N];
    for (int i = 1; i <= N; i ++) {
        a[i] = vis[i] = 0;
    }

    auto run = [&] () {
        sprintf(fn, "%s.in", fname.c_str());
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        fclose(f);

        sprintf(fn, "std.exe < %s.in > %s.ans", fname.c_str(), fname.c_str());
        system(fn);
    };

    run();
    while (M) {
        int p, v;
        do {
            p = Rand() % N + 1;
        } while (a[p]);
        do {
            v = Rand() % N + 1;
        } while (vis[v]);
        a[p] = v;
        
        run();

        int ans = 0;
        sprintf(fn, "%s.ans", fname.c_str());
        FILE *f = fopen(fn, "r");
        fscanf(f, "%d", &ans);
        fclose(f);
        if (ans <= 1) {
            a[p] = 0;
            p = v = 0;
        } else {
            M --;
        }
    }
}
int main() {
    gen_one("permutation3", 100, 0);    
    gen_one("permutation4", 100, 20);
    return 0;
}