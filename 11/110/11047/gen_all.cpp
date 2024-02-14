#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11047);
int pid;
char fn[1000];

const int MAX_N = 300000 + 5;

int a[MAX_N], c[MAX_N], gs[MAX_N], gc[MAX_N];
vector<int> g[MAX_N];

void gen_one(int N, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 10;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        for (int i = 1; i <= N; i ++) {
            a[i] = 0, c[i] = 0;
            g[i].clear();
        }
        int K = N / 22 * tid + 2;
        K = min(K, N / 2);
        if (Ty == "2") K = 2;
        assert(1 <= K && K <= N / 2);
        for (int i = 1; i <= K; i ++) {
            gs[i] = 0;
            gc[i] = Rand() % K + 1;
            if (tid % 3 == 1 && Rand() % 2) gc[i] = gc[1];
            if (Rand() % 10 == 0) gc[i] = -1;
        }
        for (int i = 1, j; i <= N; i ++) {
            j = i <= K ? i : Rand() % K + 1;
            gs[j] ++;
        }
        for (int i = 1, j; i <= N; i ++) {
            do {
                j = Rand() % K + 1;
            } while (gs[j] == 0);
            gs[j] --;
            g[j].push_back(i);
        }
        int t = 0;
        for (int i = 1; i <= K; i ++) {
            shuffle(g[i].begin(), g[i].end(), Rand);
            int la = 0;
            for (int j: g[i]) {
                t ++;
                a[j] = la;
                la = j;
                c[j] = gc[i] > 0 ? gc[i] : Rand() % K + 1;
            }
            a[g[i][0]] = la;
        }

        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            assert(1 <= a[i] && a[i] <= N);
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= N; i ++) {
            if (Ty == "i") c[i] = i;
            assert(1 <= c[i] && c[i] <= N);
            fprintf(f, "%d%c", c[i], i < N ? ' ' : '\n');
        }
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}


int main() {
    gen_one(7, "2");
    gen_one(3e5, "i");
    gen_one(3e5, "2");
    gen_one(3e5, "");
    return 0;
}