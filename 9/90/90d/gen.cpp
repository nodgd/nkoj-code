#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

mt19937 Rand;
int pid;
int N, Q, V;
int v[MAX_N];
int fath[MAX_N];
int p[MAX_N], D, d[MAX_N];

char is_prime[MAX_N];
int pn, prime[MAX_N];
int f[MAX_N];

void init() {
    V = 1e5;
    for (int i = 2; i <= V; i ++) {
        is_prime[i] = 0;
    }
    f[1] = 0;
    for (int i = 2; i <= V; i ++) {
        if (is_prime[i]) {
            prime[++ pn] = i;
            f[i] = 1;
        }
        for (int j = 1; j <= pn && i * prime[j] <= V; j ++) {
            is_prime[i * prime[j]] = 0;
            f[i * prime[j]] = i;
            if (i % prime[j] == 0) {
                break;
            }
        }
    }
}

int main() {
    Rand.seed(0x90d90d90d);

    init();
    for (pid = 1; pid <= 10; pid ++) {
        N = pid <= 2 ? 1000 :
            100000;
        Q = pid <= 2 ? 1000 : 
            pid == 3 ? 1 :
            10000;
        V = pid <= 2 ? 1000 :
            100000;
        
        if (pid == 4) {
            for (int i = 1; i <= N; i ++) v[i] = i;
            shuffle(v + 1, v + 1 + N, Rand);
        } else {
            vector<int> val;
            for (int i = 1; i <= 10; i ++) {
                int x = Rand() % V + 1;
                for (; x; x = f[x]) {
                    val.push_back(x);
                }
            }
            for (int i = 1; i <= N; i ++) {
                if (Rand() % 2) {
                    v[i] = Rand() % V + 1;
                } else {
                    v[i] = val[Rand() % val.size()];
                }
            }
        }

        d[1] = 0;
        for (int i = 2; i <= N; i ++) {
            if (pid == 5) {
                fath[i] = Rand() % (i - 1) + 1;
            } else if (pid == 6) {
                fath[i] = i - 1;
            } else {
                fath[i] = i >> 1;
                if (i > N * 0.25) fath[i] = i - 1;
                if (i > N * 0.50) fath[i] = Rand() % 5 + 1;
                if (i > N * 0.75) fath[i] = Rand() % (i - 1) + 1;
                d[i] = d[fath[i]] + 1;
                D = max(D, d[i]);
            }
        }
        D = min(D *2, N);

        for (int i = 1; i <= N; i ++) p[i] = i;
        if (pid != 5) shuffle(p + 1, p + 1 + N, Rand);
        static char fn[100];
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", v[i], i < N ? ' ' : '\n');
        }
        for (int i = 2; i <= N; i ++) {
            fprintf(f, "%d %d\n", p[i], p[fath[i]]);
        }
        fprintf(f, "%d\n", Q);
        for (int i = 1; i <= Q; i ++) {
            int x = Rand() % N + 1;
            int r = Rand() % D + 1;
            fprintf(f, "%d %d\n", x, r);
        }
        fclose(f);

        sprintf(fn, "std1.exe < data/%d.in > data/%d.ans", pid, pid);
        int t = clock();
        system(fn);
        printf("pid=%d, clock=%d\n", pid, clock() - t);
    }
    return 0;
}