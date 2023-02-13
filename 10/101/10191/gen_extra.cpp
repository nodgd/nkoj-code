#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(0x1019dd);
int sid, pid;
char fn[1000];

const int MAX_N = 100000 + 5;

int N, Q, W, K, P;
int B, b[MAX_N], a[MAX_N];
int isp[MAX_N], mu[MAX_N], op[MAX_N];

void init(int n) {
    for (int i = 2; i <= n; i ++) {
        isp[i] = 1;
    }
    mu[1] = 1;
    for (int i = 2; i <= n; i ++) {
        if (isp[i]) {
            mu[i] = -1;
            for (int j = 1; i * j <= n; j ++) {
                isp[i * j] = 0;
                mu[i * j] = j % i ? - mu[j] : 0;
            }
        }
    }
}

void gen_one(int N_, int Q_, int W_, int P_, int K_) {
    sprintf(fn, "data_ex.in");
    FILE *f = fopen(fn, "w");

    N = N_, Q = Q_, W = W_, P = P_, K = K_;
    if (P > Q) P = Q;
    fprintf(stderr, "%s  N=%d,Q=%d,W=%d,P=%d,K=%d\n", fn, N, Q, W, P, K);
    fprintf(f, "%d %d\n", N, Q);

    set<int> sb;
    for (int i = 1; i <= K; i ++) {
        B = i == 1 ? 1 : i < K ? 100 : W;
        do {
            b[i] = Rand() % B + 1;
        } while (!mu[b[i]] || sb.count(b[i]));
        sb.insert(b[i]);
    }
    shuffle(b + 1, b + 1 + K, Rand);

    for (int i = 1; i <= N; i ++) {
        a[i] = i <= K ? b[i] : b[Rand() % K + 1];
    }
    shuffle(a + 1, a + 1 + N, Rand);
    for (int i = 1; i <= N; i ++) {
        assert(mu[a[i]]);
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }

    for (int i = 1; i <= Q; i ++) {
        op[i] = Rand() % 20 ? 2 : 1;
    }
    for (int i = 1, j; i <= P; i ++) {
        do {
            j = Rand() % Q + 1;
        } while (op[j] == 3);
        op[j] = 3;
    }
    for (int i = 1; i <= Q; i ++) {
        if (op[i] == 1) {
            int k = Rand() % N + 1;
            int w = b[Rand() % K + 1];
            fprintf(f, "%d %d %d\n", op[i], k, w);
        } else if (op[i] == 2) {
            int l = 1 + Rand() % (N / 10);
            int r = N - Rand() % (N / 10);
            if (l > r) swap(l, r);
            fprintf(f, "%d %d %d\n", op[i], l, r);
        } else {
            int l, r, w, tmp = Rand() % 20;
            if (tmp <= 15) {
                l = 1 + Rand() % (N / 10) + Rand() % (N / 10);
                r = N - Rand() % (N / 10) - Rand() % (N / 10);
                if (l > r) swap(l, r);
            } else if (tmp <= 17) {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
                if (l > r) swap(l, r);
            } else {
                l = Rand() % N + 1;
                for (r = l; r < N && Rand() % 3 == 0; r ++);
            }

            tmp = Rand() % 20;
            if (tmp <= 15) {
                w = W - Rand() % (W / 10);
            } else if (tmp <= 17) {
                w = Rand() % W + 1;
            } else {
                w = Rand() % 100 + 1;
            }
            fprintf(f, " %d %d %d %d\n", op[i], l, r, w);
        }
    }
    fclose(f);

    sprintf(fn, "std.exe < data_ex.in > data_ex.out");
    system(fn);
}

int main() {
    Rand.seed(666);
    
    init(1e5);
    gen_one(100000, 100000, 100000, 1000, 10);

    return 0;
}