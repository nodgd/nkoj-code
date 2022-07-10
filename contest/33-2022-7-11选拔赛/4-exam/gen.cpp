#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand;
const int MAX_N = 200000 + 5;

int N, Q, V, Vs;
pair<int,int> e[MAX_N];
int fath[MAX_N], p[MAX_N], q[MAX_N];
int vd[MAX_N], vv[MAX_N];

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }
    // Rand.seed(0x1d1d);

    N = 200;
    Q = 200;
    (Rand() & 1 ? N : Q) --;
    V = 1e9;
    Vs = sqrt(V);
    for (int i = 2; i <= N; i ++) {
        if (i <= N * 0.5) {
            fath[i] = i - 1;
        } else if (i <= N * 0.75) {
            fath[i] = Rand() & 1 ? 1 : N * 0.5;
        } else {
            fath[i] = Rand() % (i - 1) + 1;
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
    shuffle(p + 1, p + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        q[p[i]] = i;
    }
    // for (int i = 1; i <= N; i ++) {
    //     printf("%3d%c", vd[i], i < N ? ' ' : '\n');
    // }
    // for (int i = 1; i <= N; i ++) {
    //     printf("%3d%c", vv[i], i < N ? ' ' : '\n');
    // }

    printf("%d %d\n", N, Q);
    for (int i = 2; i <= N; i ++) {
        int x = p[i], y = p[fath[i]];
        if (Rand() & 1) swap(x, y);
        printf("%d %d\n", x, y);
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d%c", vd[q[i]], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int x = Rand() % N + 1;
        int y = Rand() % N + 1;
        if ((Rand() & 7) && x < y) swap(x, y);
        int s = Rand() % (V + 1);
        if (Rand() & 7) s = vv[x] - (Rand() & 1);
        s = max(s, 0);
        printf("%d %d %d\n", p[x], p[y], s);
    }
    return 0;
}