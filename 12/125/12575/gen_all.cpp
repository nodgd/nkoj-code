#include <bits/stdc++.h>

using namespace std;

mt19937 Rand((random_device())());
int pid;
char fn[1000];

const int MAX_N = 200 + 5;

void gen_one(string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    static int T, N, M;
    static int e[MAX_N][MAX_N], p[MAX_N];

    vector<int> ns;
    if (Ty == "small") {
        ns.resize(T = 1000, 3);
        for (int s = T * 9; s <= 40000 - 50; ) {
            int i = max(max(Rand() % T, Rand() % T), Rand() % T);
            if (s + ns[i] * 2 + 1 > 40000) continue;
            s += ns[i] * 2 + 1, ns[i] ++;
        }
        sort(ns.begin(), ns.end());
    } else if (Ty == "full") {
        ns.resize(T = 1, 200);
    } else {
        ns.resize(T = 4, 100);
    }

    fprintf(fin, "%d\n", T);
    for (int tid = 0; tid < T; tid ++) {
        N = ns[tid], M = 0;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                e[i][j] = 0;
            }
            p[i] = i;
        }

        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 2; i <= N; i ++) {
            int j = i - 1;
            if (Ty != "line") {
                if (tid == 0) j = Rand() % (i - 1) + 1;
                if (tid == 1) j = i - 1 - Rand() % 5;
                if (tid == 2) j = Rand() % 15 ? i - 1 : 1;
                if (tid == 3) j = i >> 1;
            }
            j = max(min(j, i - 1), 1);
            e[p[i]][p[j]] = e[p[j]][p[i]] = 1;
            M ++;
        }
        if (Ty == "rand" || Ty == "full") {
            for (int i = 1; i <= N * 3; i ++) {
                int x, y;
                do {
                    x = Rand() % N + 1;
                    y = Rand() % N + 1;
                } while (x == y || e[x][y]);
                e[x][y] = e[y][x] = 1;
                M ++;
            }
        }
        vector<pair<int,int>> edge;
        for (int i = 1; i <= N; i ++) {
            for (int j = i + 1; j <= N; j ++) {
                if (e[i][j]) {
                    int x = i, y = j;
                    if (Rand() & 1) swap(x, y);
                    edge.push_back(make_pair(x, y));
                }
            }
        }
        assert(edge.size() == M);
        shuffle(edge.begin(), edge.end(), Rand);

        fprintf(fin, "%d %d\n", N, M);
        for (int i = 0; i < M; i ++) {
            fprintf(fin, "%d %d\n", edge[i].first, edge[i].second);
        }
    }
    fclose(fin);
    
    sprintf(fn, "data/%d.out", pid);
    FILE *fout = fopen(fn, "w");
    fclose(fout);
}

int main() {
    gen_one("small");
    gen_one("line");
    gen_one("tree");
    gen_one("rand");
    gen_one("full");
    return 0;
}