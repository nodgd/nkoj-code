#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(8380);

const int MAX_N = 50000 + 5;
const int MAX_M = 100000 + 5;

int tid;
pair<int,int> e[MAX_M];

void gen_rand(FILE *&f) {
    printf("gen_rand: ..\n");
    tid ++;
    int N = 50000;
    int M = 100000;
    int Q = 50000;

    fprintf(f, "%d %d %d\n", N, M, Q);
    for (int i = 1; i <= M; i ++) {
        int x, y;
        if (i <= N - 100) {
            x = i, y = i + 1 + Rand() % 100;
        } else if (i <= N + N - 200) {
            y = i - N + 200, x = y - 1 - Rand() % 100;
        } else {
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x > y);
        }
        assert(1 <= x && x < y && y <= N);
        e[i] = make_pair(x, y);
    }
    if (tid & 1) {
        for (int i = 1; i <= 20; i ++) {
            int l, r;
            do {
                l = Rand() % M + 1;
                r = l + Rand() % (M / 10) + Rand() % (M / 10);
            } while (r > M);
            shuffle(e + l, e + r + 1, Rand);
        }
    } else {
        shuffle(e + 1, e + 1 + M, Rand);
    }
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    for (int i = 1; i <= Q; i ++) {
        int u, v, l, r;
        do {
            u = Rand() % N + 1;
            v = Rand() % N + 1;
            l = Rand() % M + 1;
            r = Rand() % M + 1;
        } while (u >= v || l > r);
        fprintf(f, "%d %d %d %d\n", u, v, l, r);
    }
}

void gen_block(FILE *&f, int Bs) {
    printf("gen_block: Bs=%d\n", Bs);
    tid ++;
    int N = 50000;
    int M = 100000;
    int Q = 50000;
    int Bn = (N - 1) / Bs + 1;

    fprintf(f, "%d %d %d\n", N, M, Q);
    int M_ = 0;
    for (int i = 1; i < M; i ++) {
        int x, y;
        if (i < N) {
            x = i, y = i + 1;
        } else {
            int j = Rand() % Bn + 1;
            int l = Bs * (j - 1) + 1, r = Bs * j;
            r = min(r, N);
            do {
                x = Rand() % (r - l + 1) + l;
                y = Rand() % (r - l + 1) + l;
            } while (x >= y);
        }
        e[i] = make_pair(x, y);
    }
    if (tid & 1) {
        for (int i = 1; i <= 20; i ++) {
            int l, r;
            do {
                l = Rand() % M + 1;
                r = l + Rand() % (M / 10) + Rand() % (M / 10);
            } while (r > M);
            shuffle(e + l, e + r + 1, Rand);
        }
    } else {
        shuffle(e + 1, e + 1 + M, Rand);
    }
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", e[i].first, e[i].second);
    }
    for (int i = 1; i <= Q; i ++) {
        int u, v, l, r;
        do {
            u = Rand() % N + 1;
            v = Rand() % N + 1;
            l = Rand() % M + 1;
            r = Rand() % M + 1;
            if (Rand() % 3) {
                l = 1 + Rand() % (M / 10);
                r = M - Rand() % (M / 10);
            }
        } while (u >= v || l > r);
        fprintf(f, "%d %d %d %d\n", u, v, l, r);
    }
}


int main() {
    FILE *f = fopen("1.in", "w");

    int T = 10;
    fprintf(f, "%d\n", T);

    gen_rand(f);
    gen_block(f, 50);
    gen_block(f, 100);
    gen_rand(f);
    gen_block(f, 207);

    gen_block(f, 261);
    gen_rand(f);
    gen_block(f, 500);
    gen_block(f, 1000);
    gen_rand(f);

    fclose(f);
    system("std.exe < 1.in > 1.out");
    return 0;    
}