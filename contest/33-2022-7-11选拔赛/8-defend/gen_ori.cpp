#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x00002d);
int pid;
char fn[1000];

const int MAX_N = 300000 + 5;

int M, L;
int x[MAX_N], op[MAX_N];

void gen(int M_) {
    sprintf(fn, "data_ori/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(stderr, "pid=%d\n", pid);

    M = M_;
    L = 6000 + Rand() % 4000;

    int n = M * 0.3;
    x[1] = Rand() % L + 1;
    for (int i = 2; i <= n; i ++) {
        x[i] = x[i - 1] + L;
    }
    assert(x[n] <= 1e9);
    set<int> sx;
    for (int i = 1; i <= n; i ++) {
        sx.insert(x[i]);
    }
    for (int i = n + 1; i <= n * 2; i ++) {
        do {
            x[i] = Rand() % x[n] + 1;
        } while (x[i] < x[1] || sx.count(x[i]));
        sx.insert(x[i]);
    }
    n *= 2;
    sort(x + 1, x + 1 + n);

    for (int i = 1; i <= M; i ++) {
        op[i] = 1;
    }
    if (pid == 7 || pid == 8) {
        for (int i = n + 1; i <= M; i ++) {
            op[i] = 2;
        }
    } else {
        for (int i = 1, j; i <= M - n; i ++) {
            do {
                j = Rand() % M + 1;
            } while (j < 10 || op[j] == 2);
            op[j] = 2;
        }
    }
    n = 0;

    if (pid == 3 || pid == 4) {
        L = 0;
    }
    fprintf(f, "%d %d\n", M, L);
    for (int i = 1; i <= M; i ++) {
        if (op[i] == 1) {
            fprintf(f, "add %d\n", x[++ n]);
        } else {
            int p = Rand() % (x[n] + 1);
            if (pid == 5 || pid == 6) {
                p = Rand() % x[1];
            }
            fprintf(f, "query %d\n", p);
        }
    }
    fclose(f);
    sprintf(fn, "my-trans.exe < data_ori/%d.in 1> data/%d.ans 2> data/%d.in", pid, pid, pid);
    system(fn);
}



int main() {
    gen(3000);
    gen(3000);

    gen(300000);
    gen(300000);
    gen(300000);
    gen(300000);
    
    gen(300000);
    gen(300000);
    gen(300000);
    gen(300000);
    
    return 0;
}