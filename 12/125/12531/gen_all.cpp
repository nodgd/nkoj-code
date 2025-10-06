#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12531);
int pid;
char fn[1000];

const int MAX_N = 500000 + 5;

void gen_one(int N, int Q, string Ty) {
    fprintf(stderr, "N=%d,Q=%d,Ty=%s\n", N, Q, Ty.c_str());
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *fin = fopen(fn, "w");

    static int fath[MAX_N], val[MAX_N], hei[MAX_N];
    static vector<int> son[MAX_N];
    static pair<int,int> qry[MAX_N];

    int V = 2000;
    for (int i = 1; i <= N; i ++) {
        val[i] = Rand() % (V + 1);
        son[i].clear();
    }
    for (int i = 2, j; i <= N; i ++) {
        if (Ty == "line") j = i - 1;
        else if (Ty == "rand") j = Rand() % (i - 1) + 1;
        else if (Ty == "heap") j = i >> 1;
        else if (Ty == "high") j = i - 1 - Rand() % 5, j = max(j, 1);
        else if (Ty == "zhua") j = Rand() % 100 ? i - 1 : 1;
        else if (Ty == "long") j = Rand() % 100 ? i - 1 : i - 2, j = max(j, 1);
        else if (Ty == "star") j = Rand() % 3 ? 1 : i - 1;
        else if (Ty == "mix") {
            j = i >> 1;
            if (i > N * 0.25) j = i - 1;
            if (i > N * 0.50) j = i - 1 - Rand() % 1000, j = max(j, 1);
        }
        fath[i] = j;
        son[j].push_back(i);
    }
    function<void(int)> dfs = [&] (int u) {
        hei[u] = 1;
        for (int v: son[u]) {
            dfs(v);
            hei[u] = max(hei[u], hei[v] + 1);
        }
    };
    dfs(1);
    set<pair<int,int>> qs;
    for (int i = 1; i <= Q; i ++) {
        do {
            int x = Rand() % N + 1;
            int d = max(Rand() % hei[x], Rand() % hei[x]);
            qry[i] = make_pair(x, d);
        } while (qs.count(qry[i]));
        qs.insert(qry[i]);
    }

    fprintf(fin, "%d %d\n", N, Q);
    for (int i = 2; i <= N; i ++) {
        fprintf(fin, "%d%c", fath[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(fin, "%d%c", val[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        fprintf(fin, "%d %d\n", qry[i].first, qry[i].second);
    }
    fclose(fin);
}

int main() {
    gen_one(20, 20, "rand");
    gen_one(5e3, 5e3, "long");
    gen_one(5e5, 5e5, "line");
    gen_one(5e5, 5e5, "rand");
    gen_one(5e5, 5e5, "heap");
    gen_one(5e5, 5e5, "high");
    gen_one(5e5, 5e5, "zhua");
    gen_one(5e5, 5e5, "long");
    gen_one(5e5, 5e5, "star");
    gen_one(5e5, 5e5, "mix");

    for (int p = 1; p <= pid; p ++) {
        fprintf(stderr, "p=%d\n", p);
        sprintf(fn, "my-baoli.exe < data/%d.in > data/%d.out", p, p);
        system(fn);
    }
    return 0;
}