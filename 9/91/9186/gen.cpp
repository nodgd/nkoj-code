#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
int pid;
char fn[100];
const int MAX_N = 500000 + 5;
const char w[5] = "VK?";

int T, N;
char s[MAX_N];

void gen1(int T_) {
    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    T = T_;
    vector<int> n(T, 1);
    for (int i = T + 1; i <= 500000; i ++) {
        int j = Rand() % T;
        if (Rand() & 1) j = Rand() % min(5, T);
        n[j] ++;
    }

    fprintf(f, "%d\n", T);
    for (int t = 1; t <= T; t ++) {
        fprintf(f, "\n");
        N = n[t - 1];
        fprintf(f, "%d\n", N);
        for (int j = 1; j <= N; j ++) {
            s[j] = w[Rand() % 3];
        }
        s[N + 1] = 0;
        fprintf(f, "%s\n", s + 1);
    }
    fclose(f);
}
void gen2(int T_, int ty = 1) {
    sprintf(fn, "%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    T = T_;
    vector<int> n(T, 1);
    for (int i = T + 1; i <= 500000; i ++) {
        int j = Rand() % T;
        if (Rand() & 1) j = Rand() % min(5, T);
        n[j] ++;
    }

    fprintf(f, "%d\n", T);
    for (int t = 1; t <= T; t ++) {
        fprintf(f, "\n");
        N = n[t - 1];
        fprintf(f, "%d\n", N);
        for (int j = 1; j <= N; j ++) {
            s[j] = '?';
        }
        if (ty) {
            int n = N / 1000;
            n = max(n, 10);
            n = Rand() % n + 1;
            n = min(n, N);
            for (int j = 1; j <= n; j ++) {
                int i = Rand() % N + 1;
                s[i] = w[Rand() & 1];
            }
        }
        s[N + 1] = 0;
        fprintf(f, "%s\n", s + 1);
    }
    fclose(f);
}

int main() {
    Rand.seed(9186);
    gen1(500000), gen1(50000), gen1(700), gen1(10), gen1(1);
    gen2(50000), gen2(700), gen2(10), gen2(1);
    gen2(50000, 0), gen2(1, 0);
    return 0;
}