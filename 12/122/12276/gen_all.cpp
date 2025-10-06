#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(12276);
int sid, pid;
char fn[1000];

const int MAX_N = 200000 + 5;

void gen_one(int N_) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *fin = fopen(fn, "w");

    int T = 10;
    fprintf(fin, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = N_;
        if (tid == 2) N -= Rand() % 3 + 1;
        fprintf(fin, "%d\n", N);
        static int v[MAX_N];
        if (tid <= 2) {
            for (int i = 1; i <= N; i ++) {
                v[i] = Rand() % i + 1;
            }
        } else if (tid == 3) {
            for (int i = 1; i <= N; i ++) {
                v[i] = i == 1 ? 1 : Rand() % (i - 1) + 1;
            }
        } else if (tid == 4) {
            for (int i = 1; i <= N; i ++) {
                v[i] = i;
            }
        } else if (tid == 5 || tid == 6) {
            for (int i = 1; i <= N; i ++) {
                v[i] = max(1, i - 1);
            }
        } else if (tid == 7 || tid == 8) {
            for (int i = 1; i <= N; i ++) {
                v[i] = max(i - 1 - i % 2, 1);
            }
        } else if (tid == 9 || tid == 10) {
            for (int i = 1; i <= N; i ++) {
                v[i] = max(i - 1 - i % 200, 1);
            }
        }
        if (tid == 8 || tid == 5) {
            int x, y;
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (v[x] <= y && v[y] <= x);
            swap(v[x], v[y]);
        }
        for (int i = 1; i <= N; i ++) {
            fprintf(fin, "%d%c", v[i], i < N ? ' ' : '\n');
        }
    }
    fclose(fin);
}

int main() {
    sid = 1, pid = 0;
    gen_one(5);

    sid = 2, pid = 0;
    gen_one(10);
    
    sid = 3, pid = 0;
    gen_one(2e5);

    sid = 4, pid = 0;
    gen_one(2e5);

    sid = 5, pid = 0;
    gen_one(2e5);

}