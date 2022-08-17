#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x96bb);
int pid;
char fn[100];

const int MAX_N = 200 + 5;
const int MAX_SN = 300;

int T, N;
struct Edge {
    int x, y;
};
struct Tree {
    int n;
    Edge e[MAX_N];
    Tree() {
        memset(this, 0, sizeof(*this));
    }
    void write(FILE *&f) {
        fprintf(f, "%d\n", n);
        if (n > 1) {
            shuffle(e + 1, e + n - 1, Rand);
        }
        static int deg[MAX_N];
        for (int i = 1; i <= n; i ++) {
            deg[i] = 0;
        }
        for (int i = 1; i < n; i ++) {
            int x = e[i].x, y = e[i].y;
            assert(++ deg[x] <= 6 && ++ deg[y] <= 6);
            if (Rand() & 1) {
                swap(x, y);
            }
            fprintf(f, "%d %d\n", x, y);
        }
    }
};
vector<Tree> tr;

int fath[MAX_N];

void gen_small() {
    int sn = 0;
    auto flush = [&] () {
        sprintf(fn, "data/%d.in", ++ pid);
        FILE *f = fopen(fn, "w");
        T = tr.size();
        fprintf(f, "%d\n", T);
        for (int i = 0; i < T; i ++) {
            tr[i].write(f);
        }
        fclose(f);
        f = NULL;
        sn = 0;
        tr.clear();
    };
    static vector<int> son[MAX_N];
    function<string(int u)> dfs = [&] (int u) -> string {
        vector<string> sv;
        for (int v: son[u]) {
            sv.push_back(dfs(v));
        }
        sort(sv.begin(), sv.end());
        string res = "(";
        for (string &s: sv) {
            res += s;
        }
        return res + ")";
    };

    static int deg[MAX_N];
    for (N = 1; N <= 8; N ++) {
        set<string> trs;
        for (int tid = 1; tid <= 1000; tid ++) {
            for (int i = 1; i <= N; i ++) {
                son[i].clear();
                deg[i] = 0;
            }
            for (int i = 2; i <= N; i ++) {
                if (tid == 1) {
                    fath[i] = i - 1;
                } else if (tid == 2) {
                    fath[i] = i == 2 ? 1 : fath[i - 1];
                    fath[i] += deg[fath[i]] == 6;
                } else if (tid == 3) {
                    fath[i] = i >> 1;
                } else if (tid == 4) {
                    fath[i] = (i + 1) / 3;
                } else {
                    do {
                        fath[i] = Rand() % (i - 1) + 1; 
                    } while (deg[fath[i]] >= 6);
                }
                deg[i] ++, deg[fath[i]] ++;
                son[fath[i]].push_back(i);
            }
            string h = dfs(1);
            if (!trs.count(h)) {
                trs.insert(h);
                if (sn + N > MAX_SN) {
                    flush();
                }
                sn += N;
                Tree t;
                t.n = N;
                for (int i = 2; i <= N; i ++) {
                    t.e[i - 1] = (Edge) {fath[i], i};
                }
                tr.push_back(t);
            }
        }
        fprintf(stderr, "N=%d, trs.size=%d\n", N, (int)trs.size());
    }
    if (sn) {
        flush();
    }
}

void gen_big(string ty) {
    fprintf(stderr, "ty=%s\n", ty.c_str());
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    T = 2;
    fprintf(f, "%d\n", T);
    static int deg[MAX_N];
    for (N = 100; N <= 200; N <<= 1) {
        for (int i = 1; i <= N; i ++) {
            deg[i] = 0;
        }
        for (int i = 2; i <= N; i ++) {
            if (ty == "line") {
                fath[i] = i - 1;
            } else if (ty == "binary") {
                fath[i] = i >> 1;
            } else if (ty == "all6") {
                fath[i] = i == 2 ? 1 : fath[i - 1];
                fath[i] += deg[fath[i]] == 6;
            } else if (ty == "random") {
                do {
                    fath[i] = Rand() % (i - 1) + 1;
                } while (deg[fath[i]] >= 6);
            }
            deg[i] ++, deg[fath[i]] ++;
        }
        Tree t;
        t.n = N;
        for (int i = 2; i <= N; i ++) {
            t.e[i - 1] = (Edge) {i, fath[i]};
        }
        t.write(f);
    }
    fclose(f);
}

int main() {
    gen_small();
    gen_big("line");
    gen_big("binary");
    gen_big("all6");
    gen_big("random");
    gen_big("random");
    return 0;
}