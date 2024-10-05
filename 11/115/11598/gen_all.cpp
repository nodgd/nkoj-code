#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11598);
int pid;
char fn[1000];

const int MAX_N = 300 + 5;

int a[MAX_N][MAX_N];
int fath[MAX_N];
vector<int> tv[MAX_N];
struct TreeEdge {
    int x, y, z;
    bool operator < (const TreeEdge &t) const {
        return z > t.z;
    }
} te[MAX_N];
int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}
    
void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int T = 9e5 / (N_ * N_);
    T = min(T, 1000);
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = 0;
        for (int i = 1; i <= 5; i ++) {
            int n = N_ - Rand() % 30;
            N = max(N, n);
        }

        static int p[MAX_N];
        for (int i = 1; i <= N; i ++) {
            p[i] = i;
            fath[i] = i;
            tv[i].clear();
            tv[i].push_back(i);
        }
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            if (tid == 1) j = i >> 1;
            if (tid == 2) j = (i + 1) / 3;
            if (tid == 3) j = i - 1;
            if (tid == 4) j = i - 1 - Rand() % 10, j = max(j, 1);
            int z = 3;
            for (; z && Rand() % 2; z --);
            if (Rand() % 6) z = 3;
            if (tid == 5) z = 3;
            if (tid == 6) z = Rand() % 2 ? 3 : 2;
            if (tid == 7) z = Rand() % 2 ? 3 : 1;
            if (tid == 8) z = Rand() % 2 ? 2 : 1;
            if (tid == 9) z = Rand() % 2 ? 1 : 0;
            te[i - 1] = (TreeEdge){p[j], p[i], z};
        }

        sort(te + 1, te + N);
        for (int i = 1; i < N; i ++) {
            int u = get_fath(te[i].x), v = get_fath(te[i].y);
            for (int x: tv[u]) {
                for (int y: tv[v]) {
                    a[x][y] = te[i].z;
                    a[y][x] = te[i].z;
                }
            }
            if (tv[u].size() < tv[v].size()) swap(u, v);
            for (int y: tv[v]) tv[u].push_back(y);
            fath[v] = u;
        }

        if (tid % 9 == 0) {
            int x, y, z;
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
                z = Rand() % 4;
            } while (x == y || z == a[x][y]);
            if (Rand() % 3) {
                a[x][y] = a[y][x] = z;
            } else if (Rand() % 2) {
                a[x][y] = z;
            } else {
                a[x][x] = Rand() % 3 + 1;
            }
        }
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                fprintf(f, "%d%c", a[i][j], j < N ? ' ' : '\n');
                a[i][j] = 0;
            }
        }

    }
    fclose(f);
    sprintf(fn, "cp spj_nkoj.cpp data/%d.out", pid);
    system(fn);
}

int main() {
    gen_one(30);
    gen_one(300);
}