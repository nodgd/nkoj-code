#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x106c);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;


void gen_one(int N, int M, int Q, string Ty = "") {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    static int n, cnt[MAX_N], c[MAX_N];
    static vector<int> ver[MAX_N];
    n = N >> 1;
    for (int i = 1; i <= N; i ++) cnt[i] = 0;
    for (int i = 1; i <= N; i ++) {
        int j = i <= n ? i : Rand() % n + 1;
        if (i > n && Rand() % 3 == 0) j = Rand() % 5 + 1;
        cnt[j] ++;
    }
    shuffle(cnt + 1, cnt + 1 + n, Rand);
    ver[0].clear();
    for (int i = 1; i <= N; i ++) {
        ver[0].push_back(i);
        ver[i].clear();
    }
    shuffle(ver[0].begin(), ver[0].end(), Rand);
    for (int i = 1, t = 0; i <= n; i ++) {
        t += cnt[i];
        for (int j = 1; j <= cnt[i]; j ++) {
            int x = ver[0].back();
            ver[0].pop_back();
            ver[i].push_back(x);
            c[x] = t;
        }
    }

    static int ex[MAX_N], ey[MAX_N], qx[MAX_N], qy[MAX_N];
    int D = 10 * n / M;
    set<pair<int,int>> es;
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i < n / 10) {
            x = i * 10 - 6;
            y = i * 10 + 6;
            x = ver[x][Rand() % cnt[x]];
            y = ver[y][Rand() % cnt[y]];
            if (x > y) swap(x, y);
        } else {
            do {
                do {
                    x = Rand() % n + 1;
                    y = x + Rand() % D;
                } while (x <= 1 || y >= n);
                x = ver[x][Rand() % cnt[x]];
                y = ver[y][Rand() % cnt[y]];
                if (x > y) swap(x, y);
            } while (x == y || es.count(make_pair(x, y)));
        }
        es.insert(make_pair(x, y));
        if (Rand() & 1) swap(x, y);
        ex[i] = x, ey[i] = y;
    }
    es.clear();
    for (int i = 1; i <= Q; i ++) {
        int x, y;
        do {
            x = Rand() % N + 1;
            y = Rand() % N + 1;
            if (x > y) swap(x, y);
        } while (es.count(make_pair(x, y)));
        if (Rand() & 1) swap(x, y);
        qx[i] = x, qy[i] = y;
    }

    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", c[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", ex[i], ey[i]);
    }
    for (int i = 1; i <= Q; i ++) {
        fprintf(f, "%d %d\n", qx[i], qy[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(100, 8, 20);
    gen_one(100, 8, 20);
    gen_one(100, 100, 100);
    gen_one(100, 100, 100, "c[i]=i");
    gen_one(100, 100, 100, "c[i]=i");

    gen_one(5e4, 5e4, 5e4);
    gen_one(2e5, 2e5, 2e5);
    gen_one(2e5, 2e5, 2e5);
    gen_one(5e5, 5e5, 5e5);
    gen_one(5e5, 5e5, 5e5);    
}