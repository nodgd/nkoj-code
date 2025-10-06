#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12279);
int sid, pid;
char fn[1000];

const int MAX_N = 500000 + 5;

void gen_one() {
    sprintf(fn, "data/%02d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    vector<pair<int,int>> nm;
    if (1) {
        int n = sid == 3 ? 5 :
                sid == 4 ? 50 :
                sid == 5 ? 300 :
                sid == 6 ? 2e3 :
                sid == 7 || sid == 8 ? 5e4 :
                5e5;
        int m = sid == 2 ? 2 :
                n;
        int t = sid == 3 ? 1e5 :
                sid == 4 ? 4 :
                2;
        for (int i = 1; i <= t; i ++) {
            nm.push_back(make_pair(n, m));
        }
    }
    int T = nm.size();

    fprintf(fin, "%d %d\n", T, sid);
    for (int tid = 1; tid <= T; tid ++) {
        int N, M, C;
        N = nm[tid - 1].first;
        M = nm[tid - 1].second;
        if (sid == 1) {
            C = 0;
        } else if (sid == 7 || sid == 2) {
            C = tid == 1 ? 20 : 1;
            C = min(C, M);
        } else if (sid == 3) {
            C = Rand() % (M + 1);
        } else if (sid == 4) {
            C = tid == 1 ? M : 
                tid == 2 ? M / 3 :
                tid == 3 ? M / 9 :
                1;
        } else {
            C = tid == 1 ? M - Rand() % (M / 3) :
                Rand() % ((int)sqrt(M));
        }
        fprintf(fin, "%d %d %d\n", N, M, C);
        
        static long long a[MAX_N];
        for (int i = 1; i <= N; i ++) a[i] = 0;
        if (sid == 2 && tid == 1) {
            int x = Rand() % N + 1;
            for (int i = x; i <= N; i ++) {
                a[i] = Rand() % 5 > 0;
            }
            a[x] = 2;
        } else if (C <= 5 || tid == T) {
            for (int i = 1; i <= N; i ++) {
                a[i] = Rand() % (M + 1);
            }
        } else {
            for (int i = 1; sqrt(i) * C <= M * 10; i ++) {
                int j = Rand() % N + 1;
                a[j] += C, a[j + 1] -= C;
                if (Rand() & 1) a[1] ++, a[j + 1] --;
                else a[j] ++, a[N + 1] --;
            }
            for (int i = 1; i <= N + 1; i ++) {
                a[i] += a[i - 1];
                if (a[i - 1] > M) a[i - 1] = M;
                if (a[i - 1] < 0) a[i - 1] = 0;
            }
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(fin, "%lld%c", a[i], i < N ? ' ' : '\n');
        }
    }

    fclose(fin);
    sprintf(fn, "std.exe < data/%02d-%02d.in > data/%02d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    gen_one();
    sid = 2, pid = 0;
    gen_one();
    sid = 3, pid = 0;
    gen_one();
    sid = 4, pid = 0;
    gen_one();
    sid = 5, pid = 0;
    gen_one();
    sid = 6, pid = 0;
    gen_one();
    sid = 7, pid = 0;
    gen_one();
    sid = 8, pid = 0;
    gen_one();
    sid = 9, pid = 0;
    gen_one();
    sid = 10, pid = 0;
    gen_one();
    return 0;
}