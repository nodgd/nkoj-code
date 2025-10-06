#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0xCF936E);
int pid;
char fn[1000];

const int MAX_N = 300000 + 5;

void gen_one(int N) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    int M = 3e5;
    int Q = N;

    static pair<int,int> a[MAX_N];
    static set<int> ma[MAX_N];
    const int dx[8] = {-1, -1, 0, 1, 1, 1, 0, -1};
    const int dy[8] = {0, 1, 1, 1, 0, -1, -1, -1};

    for (int i = 0; i < MAX_N; i ++) ma[i].clear();
    a[1] = make_pair(M / 2, M / 2);
    ma[a[1].first].insert(a[1].second);
    for (int i = 2, d_la = 0; i <= N; i ++) {
        int j, d, x, y, r = 0;
        while (1) {
            r ++;
            if (pid == 1) {
                j = Rand() % (i - 1) + 1;
                d = Rand() % 4 * 2;
            } else if (pid == 2) {
                j = i - 1 - Rand() % 20, j = max(j, 1);
                if (r > 500) j = Rand() % (i - 1) + 1;
                d = (Rand() % 5 > 0) * 2 + (Rand() % 2 > 0) * 4;
            } else if (pid == 3 || pid == 4) {
                j = Rand() % (i - 1) + 1;
                if (Rand() % 20) j = i - 1;
                d = (Rand() % 50 > 0) * 2 + (Rand() % 2 > 0) * 4;
                if (pid == 4) d = d + 2 & 7;
            } else if (pid == 5) {
                j = Rand() % (i - 1) + 1;
                d = Rand() % 4 * 2;
                if (Rand() % 300) j = i - 1, d = d_la;
            }
            x = a[j].first + dx[d];
            y = a[j].second + dy[d];
            if (x < 1 || x > M || y < 1 || y > M) continue;
            if (ma[x].count(y)) continue;
            int f[8] = {}, c = 0;
            for (int k = 0; k < 8; k ++) {
                f[k] = ma[x + dx[k]].count(y + dy[k]);
            }
            for (int k = 0; k < 8; k ++) {
                c += f[k] != f[k + 1 & 7];
            }
            if (c > 2) continue;
            break;
        }
        d_la = d;
        a[i] = make_pair(x, y);
        ma[x].insert(y);
    }

    if (1) {
        sprintf(fn, "data/%d.txt", pid);
        FILE *fout = fopen(fn, "w");
        for (int x = -1000; x <= 1000; x ++) {
            for (int y = -1000; y <= 1000; y ++) {
                fprintf(fout, "%c", ma[M / 2 + x].count(M / 2 + y) ? '#' : '.');
            }
            fprintf(fout, "\n");
        }
        fclose(fout);
    }

    shuffle(a + 1, a + 1 + N, Rand);
    fprintf(fin, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(fin, "%d %d\n", a[i].first, a[i].second);
    }
    fprintf(fin, "%d\n", Q);
    bitset<MAX_N> vis;
    for (int i = 1; i <= Q; i ++) {
        int t = Rand() % 2 + 1, x, y, j;
        while (1) {
            j = Rand() % N + 1;
            x = a[j].first, y = a[j].second;
            if (t == 1 && vis[j]) continue;
            break;
        }
        if (t == 1) vis[j] = 1;
        fprintf(fin, "%d %d %d\n", t, x, y);
    }
    fclose(fin);

    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(10e4);
    gen_one(15e4);
    gen_one(20e4);
    gen_one(25e4);
    gen_one(30e4);
}