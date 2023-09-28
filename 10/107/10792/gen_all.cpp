#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x10792);
int pid;
char fn[1000];

const int MAX_N = 100000 + 5;

void gen_one(int N_) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int T = 1000000 / N_;
    int A = 1e5;
    fprintf(f, "%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = N_;
        for (; N > 1 && Rand() % 5 == 0; N --);
        fprintf(f, "%d\n", N);
        static int fath[MAX_N], p[MAX_N];
        static pair<int,int> e[MAX_N];
        int ty = Rand() % 3;
        if (ty == 0) {
            for (int i = 2; i <= N; i ++) {
                fath[i] = i >> 1;
                if (i > N * 0.25) fath[i] = i - N * 0.3;
                if (i > N * 0.75) fath[i] = Rand() % (i - 1) + 1;
                fath[i] = min(max(fath[i], 1), i - 1);
            }
        } else if (ty == 1) {
            for (int i = 2; i <= N; i ++) {
                fath[i] = i - 1;
                if (i <= N * 0.7 && Rand() % 100 == 0) fath[i] = Rand() % 100 + 1;
                if (i > N * 0.7) fath[i] = Rand() % (int)sqrt(i) + 1;
                fath[i] = min(max(fath[i], 1), i - 1);
            }
        } else {
            for (int i = 2; i <= N; i ++) {
                fath[i] = i - 1 - Rand() % (int)(log2(i) + 1);
                if (i % 4) fath[i] = Rand() % 100 + 1;
                fath[i] = min(max(fath[i], 1), i - 1);
            }
        }
        for (int i = 2; i <= N; i ++) {
            e[i - 1] = make_pair(i, fath[i]);
        }
        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(e + 1, e + N, Rand);
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 1; i < N; i ++) {
            int x = e[i].first, y = e[i].second;
            if (Rand() & 1) swap(x, y);
            fprintf(f, "%d %d\n", x, y);
        }

        static pair<int,int> dc[MAX_N];
        if (!dc[1].first) {
            for (int i = 1; i <= N; i ++) {
                dc[i].second = i;
                for (int j = i; j <= N; j += i) {
                    dc[j].first ++;
                }
            }
            sort(dc + 1, dc + 1 + N);
            reverse(dc + 1, dc + 1 + N);
            // for (int i = 1; i <= 300; i ++) {
            //     fprintf(stderr, "dc[i]=(%d,%d)\n", dc[i].first, dc[i].second);
            // }
        }
        int ty_a = Rand() % 3 + 1;
        int ty_b = Rand() % 3 + 1;
        for (int i = 1; i <= N; i ++) {
            int a = Rand() % A + 1;
            int b = Rand() % A + 1;
            int j = Rand() % N + 1;
            for (; j > 1 && Rand() % 3 == 0; j >>= 1);
            if (ty_a == 1) {
                if (Rand() % 10) a = dc[j].second;
            } else if (ty_a == 2) {
                if (Rand() % 10) a = dc[N - j + 1].second;
            }
            if (ty_b) {
                for (; b > 1 && Rand() % 3 == 0; b >>= 1);
                if (ty_b == 2) b = A - b + 1;
            }
            fprintf(f, "%d %d\n", a, b);
        }
    }
    fclose(f);
    sprintf(fn, "my-5.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(100000);
    gen_one(1000);
    gen_one(10);
    return 0;
}