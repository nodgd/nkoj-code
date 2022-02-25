#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

mt19937 Rand;
int N, K, fath[MAX_N], ex[MAX_N << 1], ey[MAX_N << 1], p[MAX_N];

void gen_write() {
    set<pair<int,int>> e;
    for (int i = 1; i <= N - 1 + K; i ++) {
        int x, y;
        if (i < N) {
            x = i + 1;
            y = fath[x];
            if (Rand() & 1) swap(x, y);
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x == y || e.count(make_pair(x, y)));
        }
        e.insert(make_pair(x, y));
        e.insert(make_pair(y, x));
        ex[i] = x, ey[i] = y;
    }

    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    static char fn[100];
    static int pid;
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, K);
    for (int i = 1; i <= N - 1 + K; i ++) {
        fprintf(f, "%d %d\n", p[ex[i]], p[ey[i]]);
    }
    fclose(f);
}

void gen_line() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = i - 1;
    }
    gen_write();
}
void gen_star() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = 1;
    }
    gen_write();
}
void gen_binary() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = i >> 1;
    }
    gen_write();
}
void gen_mix() {
    for (int i = 2; i <= N; i ++) {
        fath[i] = i >> 1;
        if (i > N * 0.25) fath[i] = i - 1;
        if (i > N * 0.50) fath[i] = Rand() % 5 + 1;
        if (i > N * 0.75) fath[i] = Rand() % (i - 1) + 1;
    }
    gen_write();
}

int main() {
    Rand.seed(35883588);
    int K_[] = {0, 1, 2, 5, 6, 8, 9, 10};
    for (int pid = 0; pid <= 7; pid ++) {
        for (N = 1; N * (N - 1) / 2 - (N - 1) < K; N ++);
        gen_line();
        gen_star();
        gen_binary();

        N = 100000;
        K = K_[pid];
        gen_line();
        gen_star();
        gen_binary();
        gen_mix();
    }
    return 0;
}