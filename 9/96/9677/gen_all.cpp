#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x9677);
int pid;
char fn[100];

const int MAX_N = 100 + 5;
const int MAX_S = 5000 + 5;

int N, S;
int cnt[MAX_N], a[MAX_S];

void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    for (int i = 1, k = 1; i <= N; i ++) {
        for (int j = 1; j <= cnt[i]; j ++) {
            a[k ++] = i;
        }
    }
    shuffle(a + 1, a + 1 + S, Rand);
    fprintf(f, "%d\n", S);
    for (int i = 1; i <= S; i ++) {
        fprintf(f, "%d%c", a[i], i < S ? ' ' : '\n');
    }
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d.in > data/%d.ans", pid, pid);
    system(fn);
}
void gen1(int N_, int S_) {
    N = N_, S = S_;
    for (int i = 1; i <= N; i ++) {
        cnt[i] = 0;
    }
    int j0 = Rand() % N + 1;
    for (int i = 1; i <= S; i ++) {
        int j = Rand() % N + 1;
        if (S >= 300 && Rand() % 3 == 1) {
            j = j0;
        }
        cnt[j] ++;
    }
    gen_write();
}
void gen3(int N_) {
    N = N_;
    S = N + N / 2 + Rand() % (N / 2);
    for (int i = 1; i <= N; i ++) {
        cnt[i] = 1;
    }
    for (int i = N + 1; i <= S; i ++) {
        int j;
        do {
            j = Rand() % N + 1;
        } while (cnt[j] > 1);
        cnt[j] ++;
    }
    gen_write();
}

int main() {
    gen1(3, 8), gen1(3, 10);
    gen1(10, 5000);
    gen1(50, 300), gen1(50, 300);
    gen3(100);
    gen1(100, 5000), gen1(100, 5000), gen1(100, 5000), gen1(100, 5000);
    return 0;
}