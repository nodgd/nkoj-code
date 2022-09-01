#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1266f);
int pid;
char fn[100];

const int MAX_N = 500000 + 5;

int N;
pair<int,int> e[MAX_N];

void gen_write() {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    static int p[MAX_N];
    for (int i = 1; i <= N; i ++) {
        p[i] = i;
    }
    shuffle(p + 1, p + 1 + N, Rand);
    shuffle(e + 1, e + N, Rand);
    fprintf(f, "%d\n", N);
    for (int i = 1; i < N; i ++) {
        int x = e[i].first, y = e[i].second;
        x = p[x], y = p[y];
        if (Rand() & 1) swap(x, y);
        fprintf(f, "%d %d\n", x, y);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
    system(fn);
}
void gen1() {
    int K = pow(N, 0.4);
    K = max(K, 1);
    for (int i = 2; i <= N; i ++) {
        int j = i - 1;
        if (Rand() % K == 0) j = 1;
        e[i - 1] = make_pair(i, j);
    }
    gen_write();
}
void gen2() {
    for (int i = 2; i <= N; i ++) {
        e[i - 1] = make_pair(i, i >> 1);
    }
    gen_write();
}
void gen3() {
    for (int i = 2; i <= N; i ++) {
        int j = 1;
        if (Rand() % 3 == 0) {
            j = Rand() % (i - 1) + 1;
        }
        e[i - 1] = make_pair(i, j);
    }
    gen_write();
}
void gen4() {
    for (int i = 2; i <= N; i ++) {
        int j = i >> 1;
        if (i > N * 0.25) j = i - 1;
        if (i > N * 0.50) j = Rand() % 5 + 1;
        if (i > N * 0.75) j = Rand() % (i - 1) + 1;
        e[i - 1] = make_pair(i, j);
    }
    gen_write();
}


int main() {
    N = 5000;
    gen1(), gen2(), gen3(), gen4();
    N = 500000;
    gen1(), gen2(), gen3(), gen4();
    return 0;
}