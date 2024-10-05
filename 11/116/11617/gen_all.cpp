#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11617);
int pid;
char fn[1000];

const int MAX_N = 300000 + 5;
const int MAX_Q = 1000000 + 5;

void gen_one(int N, int Q) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    printf("pid=%d\n", pid);

    static pair<int,int> e[MAX_N];
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) p[i] = i;
    shuffle(p + 1, p + 1 + N, Rand);
    int n = N / 10;
    for (int i = 2; i <= N; i ++) {
        int j = i - 1;
        if (i > N / 2) {
            j = i - N / 2 - i % n + 1;
            if (Rand() % 50 == 0) {
                if (Rand() % 2) {
                    j = Rand() % (N / 2) + 1;
                } else {
                    j = i - 1;
                }
            }
        }
        e[i - 1] = make_pair(i, j);
    }
    shuffle(e + 1, e + N, Rand);

    static pair<int,int> q[MAX_Q];
    for (int i = 1; i <= Q; i ++) {
        int op, w;
        if (i <= N) {
            op = 1;
            w = Rand() % (N / 2) + 1;
            w = w - w % n + 1;
            if (Rand() % 10 == 0) {
                w = Rand() % N + 1;
            }
        } else if (i <= N * 1.5) {
            if (Rand() % 1000 == 0) {
                op = 2;
            } else if (Rand() % 2) {
                op = 0;
                w = Rand() % N + 1;
            }
        } else if (i <= N * 2.5) {
            op = 0;
            w = i - N * 1.5;
        } else if (i <= N * 2.5 + 1) {
            op = 1;
            w = Rand() % (N / 2) + 1;
        } else {
            op = Rand() % 2 ? 0 : 2;
            w = Rand() % (N / 2) + 1;
        }
        q[i] = make_pair(op, w);
    }

    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        if (Rand() % 2) swap(x, y);
        fprintf(f, "%d %d\n", p[x], p[y]);
    }
    for (int i = 1; i <= Q; i ++) {
        int op = q[i].first, w = q[i].second;
        assert(1 <= w && w <= N);
        if (op == 0 || op == 1) {
            fprintf(f, "%d %d\n", op, p[w]);
        } else {
            fprintf(f, "%d\n", op);
        }
    }
    fclose(f);
    // sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    // system(fn);
}

int main() {
    gen_one(1e5, 4e5);
    gen_one(3e5, 1e6);
    return 0;
}