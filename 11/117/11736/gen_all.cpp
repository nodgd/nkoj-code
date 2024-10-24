#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11736);
int pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");


    static int n_[MAX_N], a[MAX_N];
    int T = 200000 / N_;
    for (int i = 0; i < T; i ++) n_[i] = 1;
    for (int i = T; i < 200000; i ++) n_[Rand() % T] ++;
    int A = 1e9;

    fprintf(f, "%d\n", T);
    for (int tid = 0; tid < T; tid ++) {
        int N = n_[tid];
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % A + 1;
        }
        int m = Rand() % min(N / 10, 1000) + 1;
        vector<int> p, v;
        for (int i = 1; i <= N; i ++) {
            if (Rand() % 100 < 47) {
                p.push_back(i);
                v.push_back(a[i]);
            }
        }
        sort(v.begin(), v.end());
        for (int i = 0; i < p.size(); i ++) {
            a[p[i]] = v[i];
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10);
    gen_one(100);
    gen_one(2000);
    gen_one(50000);
    gen_one(200000);
    return 0;
}