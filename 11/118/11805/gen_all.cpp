#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11805);
int pid;
char fn[1000];

void gen_one(int N, int M) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    
    int K, L, V = 1000;
    if (pid <= 5) L = 1e6;
    else L = 1e9;
    L -= Rand() % (L / 20);
    do {
        K = Rand() % L;
    } while (__gcd(K, L) != 1);

    static int b[15], al[2005], a[2005];

    while (1) {
        for (int i = 1; i <= M; i ++) {
            b[i] = Rand() % V + 1;
        }
        for (int i = 1; i <= M * 2; i ++) {
            int x = Rand() % M + 1;
            int y = Rand() % M + 1;
            b[x] = b[y];
        }
        shuffle(b + 1, b + 1 + M, Rand);
        set<int> bs;
        for (int i = 1; i <= M; i ++) {
            bs.insert(b[i]);
        }
        if (M == 1 || bs.size() > 1) break;
    }
    for (int i = 1; i <= N; i ++) {
        do {
            a[i] = b[Rand() % M + 1];
        } while (M > 1 && a[i] == a[i - 1]);
        al[i] = 0;
    }
    a[Rand() % N + 1] = Rand() % V + 1;
    for (int l = L; l; ) {
        int t = Rand() % min(l, 500) + 1;
        t = Rand() % min(t, 100) + 1;
        int i = Rand() % N + 1;
        al[i] += t;
        l -= t;
    }

    fprintf(f, "%d %d %d %d\n", N, M, K, L);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d%c", b[i], i < M ? ' ' : '\n');
    }
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d %d\n", al[i], a[i]);
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(1, 1);
    gen_one(10, 5);
    gen_one(100, 10);
    gen_one(500, 10);
    gen_one(2000, 10);
    
    gen_one(1, 1);
    gen_one(10, 5);
    gen_one(100, 10);
    gen_one(500, 10);
    gen_one(2000, 10);
    return 0;
}