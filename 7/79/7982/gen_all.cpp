#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x7982);
int sid, pid;
char fn[1000];

set<pair<int,int>> S;
void gen_one(int N, int K) {
    sprintf(fn, "data/%d-%03d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    if (S.count(make_pair(N, K))) {
        int n = N, k = k;
        while (S.count(make_pair(n, k))) {
            n = N, k = K;
            if (N > 12) n = N - Rand() % (N / 2);
            if (K > 3) k = Rand() % (K + 1);
            if (n > 12 && k >= n - 1 && Rand() % 5) {
                k = Rand() % (n - 1);
            }
        }
        N = n, K = k;
    }
    S.insert(make_pair(N, K));

    fprintf(f, "%d %d\n", N, K);
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d-%03d.in > data/%d-%03d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    for (int k = 0; k <= 3; k ++) {
        for (int n = max(1, k); n <= k + 3; n ++) {
            gen_one(n, k);
        }
        gen_one(1e9, k);
        gen_one(1e9, k);
    }
    S.clear();
    
    sid = 2, pid = 0;
    for (int n = 1; n <= 12; n ++) {
        for (int k = 0; k <= n - 1; k ++) {
            gen_one(n, k);
        }
    }
    gen_one(12, 3000);
    gen_one(12, 3000);

    sid = 3, pid = 0;
    for (int i = 1; i <= 3; i ++) {
        gen_one(3000, 3000);
    }

    sid = 4, pid = 0;
    for (int i = 1; i <= 3; i ++) {
        gen_one(1e9, 500);
    }
    
    sid = 5, pid = 0;
    for (int i = 1; i <= 3; i ++) {
        gen_one(1e9, 3000);
    }
    return 0;
}