#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11329);
int pid;
char fn[1000];

const int MAX_M = 500000 + 5;

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int S = Rand() % N + 1;
    int W = 1e9;
    int KK = 0, K = 0;
    
    static pair<int,int> e[MAX_M];
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        if (i < N) {
            x = i + 1;
            y = i - Rand() % 20;
            y = max(y, 1);
        } else if (Rand() % 7 == 0) {
            x = S;
            do {
                y = Rand() % N + 1;
            } while (x == y);
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y);
        }
        if (Rand() & 1) swap(x, y);
        KK += (x == S) + (y == S);
        e[i] = make_pair(x, y);
    }
    K = Rand() % (KK / 4) + KK / 4;
    
    shuffle(e + 1, e + 1 + M, Rand);

    fprintf(f, "%d %d %d %d\n", N, M, K, S);
    set<int> sw;
    for (int i = 1; i <= M; i ++) {
        int x = e[i].first;
        int y = e[i].second;
        int w;
        do {
            w = Rand() % W + 1;
        } while (sw.count(w));
        sw.insert(w);
        fprintf(f, "%d %d %d\n", x, y, w);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1e4, 1e5);
    gen_one(5e4, 5e5);








}