#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12249);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N, int K, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    static int al[MAX_N], ar[MAX_N];

    int M = N;
    int R = N;
    if (sid == 4) R = min(R, 600);
    fprintf(fin, "%d %d %d\n", N, K, M);
    for (int i = 1; i <= N + M; i ++) {
        int l = Rand() % R + 1;
        int r = Rand() % R + 1;
        if (l > r) swap(l, r);
        al[i] = l;
        ar[i] = r;
    }
    if (sid == 5) {
        sort(al + 1, al + 1 + N + M);
        sort(ar + 1, ar + 1 + N + M);
        for (int i = 2; i <= N + M; i ++) {
            int j = Rand() % i + 1;
            swap(al[i], al[j]);
            swap(ar[i], ar[j]);
        }
    }
    for (int i = 1; i <= N + M; i ++) {
        fprintf(fin, "%d %d\n", al[i], ar[i]);
    }
    fclose(fin);
    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one(2e3, 14);

    sid = 2, pid = 0;
    gen_one(1e5, 1);
    
    sid = 3, pid = 0;
    gen_one(1e5, 2);
    
    sid = 4, pid = 0;
    gen_one(1e5, 8);
    
    sid = 5, pid = 0;
    gen_one(1e5, 8);
    
    sid = 6, pid = 0;
    gen_one(1e5, 8);
    
    sid = 7, pid = 0;
    gen_one(1e5, 14);
}