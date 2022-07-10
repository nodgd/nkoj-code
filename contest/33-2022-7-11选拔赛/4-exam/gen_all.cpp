#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x1d1d);
int pid;
char fn[1000];
const int MAX_N = 200000 + 5;

int N, Q, V, Vs;
pair<int,int> e[MAX_N];
int fath[MAX_N], p[MAX_N], q[MAX_N];
int vd[MAX_N], vv[MAX_N];


void gen_one(int N_, int V_, int is_line = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_;
    Q = N_;
    (Rand() & 1 ? N : Q) --;
    V = V_;
    Vs = sqrt(V);
    for (int i = 2; i <= N; i ++) {
        if (i <= N * 0.5) {
            fath[i] = i - 1;
        } else if (i <= N * 0.75) {
            fath[i] = Rand() & 1 ? 1 : N * 0.5;
        } else {
            fath[i] = Rand() % (i - 1) + 1;
        }
        if (is_line) {
            fath[i] = i - 1;
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (i == 1) {
            vv[i] = Rand() % Vs + 1;
            vd[i] = Rand() % (V + 1);
        } else if (fath[i] == i - 1 || Rand() % 100){
            int t = vv[fath[i]] * vv[fath[i]];
            do {
                vv[i] = Rand() % Vs + 1;
                vd[i] = t - vv[i];
            } while (vd[i] < -V || vd[i] > V);
        } else {
            vv[i] = Rand() % Vs + 1;
            vd[i] = Rand() % (V + 1);
        }
        p[i] = i;
    }
    if (!is_line) {
        shuffle(p + 1, p + 1 + N, Rand);
    }
    for (int i = 1; i <= N; i ++) {
        q[p[i]] = i;
    }

    fprintf(f, "%d %d\n", N, Q);
    for (int i = 2; i <= N; i ++) {
        int x = p[fath[i]], y = p[i];
        if (!is_line && (Rand() & 1)) {
            swap(x, y);
        }
        e[i - 1] = make_pair(x, y);
    }
    if (!is_line) {
        shuffle(e + 1, e + N, Rand);
    }
    for (int i = 1; i < N; i ++) {
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", vd[q[i]], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int x = Rand() % N + 1;
        int y = Rand() % N + 1;
        if ((Rand() & 7) && x < y) swap(x, y);
        int s = Rand() % (V + 1);
        if (Rand() & 7) s = vv[x] - (Rand() & 1);
        s = max(s, 0);
        fprintf(f, "%d %d %d\n", p[x], p[y], s);
    }
    fclose(f);
}

int main() {
    gen_one(200, 1e9);

    gen_one(2000, 1e9);

    gen_one(200000, 1);
    gen_one(200000, 1);
    gen_one(200000, 1);

    gen_one(200000, 1e9, 1);
    gen_one(200000, 1e9, 1);
    gen_one(200000, 1e9, 1);

    gen_one(200000, 1e9);
    gen_one(200000, 1e9);
    
}