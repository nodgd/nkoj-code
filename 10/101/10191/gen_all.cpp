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

void gen_one(int N_, int Q_, int W_, int P_, int K_, int Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    N = N_, Q = Q_, W = W_, P = P_, K = K_;
    if (P > Q) P = Q;
    fprintf(stderr, "%s  N=%d,Q=%d,W=%d,P=%d,K=%d,Ty=%d\n", fn, N, Q, W, P, K, Ty);
    fprintf(f, "%d %d\n", N, Q);

    set<int> sb;
    if (Ty == 1) {
        for (int i = 1; i <= K; i ++) {
            B = i == 1 ? 1 : i < K ? 100 : W;
            do {
                b[i] = Rand() % B + 1;
            } while (!mu[b[i]] || sb.count(b[i]));
            sb.insert(b[i]);
        }
    } else if (Ty == 2) {
        for (int i = 1; i <= K; i ++) {
            B = i << 1 <= K ? 50 : W;
            do {
                b[i] = Rand() % B + 1;
            } while (!mu[b[i]] || sb.count(b[i]));
            sb.insert(b[i]);
        }
    } else if (Ty == 3) {
        for (int i = 1; i <= K; i ++) {
            B = W;
            do {
                b[i] = Rand() % B + 1;
            } while (!mu[b[i]] || sb.count(b[i]));
            sb.insert(b[i]);
        }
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
        op[i] = Rand() % 2 + 1;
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
            int l = Rand() % N + 1;
            int r = Rand() % N + 1;
            if (l > r) swap(l, r);
            fprintf(f, "%d %d %d\n", op[i], l, r);
        } else {
            int l, r, w;
            if (Rand() & 1) {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
                if (l > r) swap(l, r);
            } else {
                l = Rand() % N + 1;
                for (r = l; r < N && Rand() % 3 == 0; r ++);
            }
            if (Rand() % 10) {
                w = Rand() % W + 1;
            } else {
                w = Rand() % 100 + 1;
            }
            fprintf(f, " %d %d %d %d\n", op[i], l, r, w);
        }
    }
    fclose(f);

    sprintf(fn, "std.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    init(1e5);

    sid = 1, pid = 0;
    gen_one(1000, 1, 1000, 1, 10, 1);
    gen_one(1000, 1, 1000, 1, 10, 2);
    gen_one(1000, 1, 1000, 1, 10, 3);

    sid = 2, pid = 0;
    gen_one(1000, 1000, 1000, 100, 10, 1);
    gen_one(1000, 1000, 1000, 100, 10, 2);
    gen_one(1000, 1000, 1000, 100, 10, 3);

    sid = 3, pid = 0;
    gen_one(10000, 10000, 10000, 300, 10, 1);
    gen_one(10000, 10000, 10000, 300, 10, 2);
    gen_one(10000, 10000, 10000, 300, 10, 3);

    sid = 4, pid = 0;
    gen_one(100000, 100000, 100000, 1000, 2, 1);
    gen_one(100000, 100000, 100000, 1000, 2, 2);
    gen_one(100000, 100000, 100000, 1000, 2, 3);

    sid = 5, pid = 0;
    gen_one(100000, 100000, 100000, 1000, 10, 1);
    gen_one(100000, 100000, 100000, 1000, 10, 1);
    gen_one(100000, 100000, 100000, 1000, 10, 2);
    gen_one(100000, 100000, 100000, 1000, 10, 2);
    gen_one(100000, 100000, 100000, 1000, 10, 3);
    gen_one(100000, 100000, 100000, 1000, 10, 3);

    sid = 0, pid = 0;
    Rand.seed(233);
    gen_one(1000, 1000, 1000, 100, 10, 1);
    gen_one(100000, 100000, 100000, 1000, 2, 2);
    gen_one(100000, 100000, 100000, 1000, 10, 3);

    return 0;
}