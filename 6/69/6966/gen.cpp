#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 150 + 5;

mt19937 Rand;
int P0, P1;
int N, M;
int fath[MAX_N], dep[MAX_N];
int cr[MAX_N], cb[MAX_N];
int vr[MAX_N], vb[MAX_N], er[MAX_N], eb[MAX_N];
int ps[MAX_N], pt[MAX_N], pr[MAX_N], pb[MAX_N];


void gen_tree(int N_, int M_, int ty) {
    N = N_, M = M_;
    if (P0 == 1) {
        M = min(M, 18);
    }
    int Xe = 10000, Xp = 1000000;
    dep[1] = 1;
    for (int i = 2; i <= N; i ++) {
        if (ty == 0) {
            fath[i] = Rand() % (i - 1) + 1;
        } else if (ty == 1) {
            fath[i] = i - 1;
        } else if (ty == 2) {
            fath[i] = i >> 1;
        } else if (ty == 3) {
            fath[i] = (i + 1) / 3;
        } else if (ty == 4) {
            fath[i] = min(i - 1ll, Rand() % 10ll + 1);
        }
        if (P0 == 4) {
            fath[i] = i - 1;
        }
        dep[i] = dep[fath[i]] + 1;
    }
    vector<pair<int,int>> path;
    for (int x = 2; x <= N; x ++) {
        cr[x] = cb[x] = 0;
        er[x] = Rand() % (Xe + 1);
        eb[x] = Rand() % (Xe + 1);
        for (int y = fath[x]; y; y = fath[y]) {
            if (P0 == 3 && dep[x] - dep[y] > 2) {
                break;
            }
            path.push_back(make_pair(y, x));
        }
    }
    int pn = path.size();
    shuffle(path.begin(), path.end(), Rand);
    for (int i = 1; i <= M; i ++) {
        int k = Rand() % pn;
        ps[i] = path[k].first;
        pt[i] = path[k].second;
        pr[i] = Rand() % (Xp + 1);
        pb[i] = Rand() % (Xp + 1);
        int pc = Rand() % 2;
        for (int x = pt[i]; x != ps[i]; x = fath[x]) {
            (pc ? cr[x] : cb[x]) ++;
        }
    }
    int mt = M * 0.1;
    for (int i = 2; i <= N; i ++) {
        if (P0 == 2) {
            vr[i] = vb[i] = M;
        } else {
            vr[i] = cr[i] + Rand() % (mt + 1);
            vr[i] = min(vr[i], M);
            vb[i] = cb[i] + Rand() % (mt + 1);
            vb[i] = min(vb[i], M);
        }
    }

    static char fn[100];
    sprintf(fn, "data/%d-%d.in", P0, ++ P1);
    printf("fn=%s\n", fn);
    FILE *f = fopen(fn, "wb");
    fprintf(f, "%d %d\n", N, M);
    for (int i = 2; i <= N; i ++) {
        fprintf(f, "%d %d %d %d %d\n", fath[i], vr[i], vb[i], er[i], eb[i]);
    }
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d %d %d\n", ps[i], pt[i], pr[i], pb[i]);
    }
    fclose(f);
}


int main() {
    Rand.seed(6966);

    P0 = 1, P1 = 0;
    gen_tree(5, 18, 0);
    gen_tree(5, 18, 1);
    gen_tree(5, 18, 2);
    gen_tree(5, 18, 3);
    gen_tree(5, 18, 4);
    gen_tree(20, 18, 0);
    gen_tree(20, 18, 1);
    gen_tree(20, 18, 2);
    gen_tree(20, 18, 3);
    gen_tree(20, 18, 4);
    gen_tree(150, 18, 0);
    gen_tree(150, 18, 1);
    gen_tree(150, 18, 2);
    gen_tree(150, 18, 3);
    gen_tree(150, 18, 4);

    P0 = 2, P1 = 0;
    gen_tree(10, 10, 0);
    gen_tree(150, 10, 0);
    gen_tree(10, 150, 0);
    gen_tree(10, 10, 2);
    gen_tree(150, 10, 2);
    gen_tree(10, 150, 2);
    gen_tree(150, 150, 0);
    gen_tree(150, 150, 1);
    gen_tree(150, 150, 2);
    gen_tree(150, 150, 3);
    gen_tree(150, 150, 4);
    
    P0 = 3, P1 = 0;
    gen_tree(10, 10, 0);
    gen_tree(150, 10, 0);
    gen_tree(10, 150, 0);
    gen_tree(10, 10, 2);
    gen_tree(150, 10, 2);
    gen_tree(10, 150, 2);
    gen_tree(150, 150, 0);
    gen_tree(150, 150, 1);
    gen_tree(150, 150, 2);
    gen_tree(150, 150, 3);
    gen_tree(150, 150, 4);
    
    P0 = 4, P1 = 0;
    gen_tree(10, 10, 1);
    gen_tree(150, 10, 1);
    gen_tree(10, 150, 1);
    gen_tree(150, 150, 1);
    gen_tree(150, 150, 1);
    
    P0 = 5, P1 = 0;
    gen_tree(10, 10, 0);
    gen_tree(150, 10, 0);
    gen_tree(10, 150, 0);
    gen_tree(10, 10, 2);
    gen_tree(150, 10, 2);
    gen_tree(10, 150, 2);
    gen_tree(150, 150, 0);
    gen_tree(150, 150, 1);
    gen_tree(150, 150, 2);
    gen_tree(150, 150, 3);
    gen_tree(150, 150, 4);
    
    return 0;
}