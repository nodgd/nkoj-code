#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xcf1801a);
int pid;
char fn[1000];

int T, N, M;


void gen_small() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    vector<pair<int,int>> a;
    T = 0;
    int sum = 0;
    for (int k = 16; ; k ++) {
        for (int i = 4; i <= k / 4; i ++) {
            if (k % i == 0) {
                a.push_back(make_pair(i, k / i));
                sum += k, T ++;
            }
            if (sum + k > 2e5 || T == 1000) break;
        }
        if (sum + k > 2e5 || T == 1000) break;
    }
    T = a.size();
    fprintf(f, "%d\n", T);
    for (int i = 0; i < T; i ++) {
        fprintf(f, "%d %d\n", a[i].first, a[i].second);
    }
    fclose(f);
}
void gen_big() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    int T = 5;
    fprintf(f, "%d\n", T);
    for (int i = 0; i < T; i ++) {
        int N = 200, M = 200;
        if (i == 0) N -= Rand() % (N / 10);
        if (i == 1) M -= Rand() % (N / 10);
        if (i == 2) N --, M --;
        fprintf(f, "%d %d\n", N, M);
    }
    fclose(f);
}

int main() {
    gen_small();
    gen_big();
    for (int i = 1; i <= pid; i ++) {
        sprintf(fn, "cp spj_nkoj.cpp data/%d.out", i);
        system(fn);
    }
    return 0;
}