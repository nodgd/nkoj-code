#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 60000 + 5;

int sid, pid;
char fn[100];
mt19937 Rand(9213 * 9213);

int N, L, B, M;
int b[MAX_N], bc[MAX_N];
int al[MAX_N], ar[MAX_N], ac[MAX_N];

void gen(double rate) {
    B = min(L + 1, N * 2);
    set<int> bs;
    fprintf(stderr, "N=%d, L=%d, B=%d\n", N, L, B);
    for (int i = 1; i <= B; i ++) {
        do b[i] = Rand() % (L + 1) + 1;
        while (bs.count(b[i]));
        bs.insert(b[i]);
    }
    sort(b + 1, b + 1 + B);
    while (1) {
        for (int i = 1; i < B; i ++) {
            bc[i] = Rand() % 3 - 1;
        }
        if (L == 1 && (bc[1] & 1) != (N & 1)) continue;
        M = bc[0] = bc[B] = 0;
        for (int i = B; i >= 1; i --) {
            bc[i] -= bc[i - 1];
            M += abs(bc[i]);
        }
        if (M > N * 2) continue;
        break;
    }
    for (int i = N; i >= 1; i --) {
        int l, r, c;
        while (1) {
            if (i * 2 <= M) {
                do {
                    l = Rand() % B + 1;
                } while (!bc[l]);
                do {
                    r = Rand() % B + 1;
                } while (bc[l] * bc[r] >= 0);
                if (l > r) swap(l, r);
                c = bc[l] > 0 ? 1 : -1;
            } else {
                l = Rand() % B + 1;
                r = Rand() % B + 1;
                if (l > r) swap(l, r);
                if (l == r) continue;
                c = (Rand() & 2) - 1;
            }
            int m = M;
            m -= abs(bc[l]) + abs(bc[r]);
            m += abs(bc[l] - c) + abs(bc[r] + c);
            if ((i - 1) * 2 < m) continue;
            if (i == 2 && m == 0) continue;
            break;
        }
        al[i] = b[l];
        ar[i] = b[r] - 1;
        ac[i] = c;
        M -= abs(bc[l]) + abs(bc[r]);
        bc[l] -= c, bc[r] += c;
        M += abs(bc[l]) + abs(bc[r]);
    }
    assert(M == 0);

    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, L);
    for (int i = 1; i <= N; i ++) {
        int c = max(ac[i], 0);
        if (Rand() * 1.0 / Rand.max() <= rate) c = -1;
        fprintf(f, "%d %d %d\n", al[i], ar[i], c);
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}
void gen_bad() {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(f, "%d %d\n", N, L);
    for (int i = 1; i <= N; i ++) {
        int l = Rand() % L + 1;
        int r = Rand() % L + 1;
        if (l > r) swap(l, r);
        int c = Rand() % 3 - 1;
        fprintf(f, "%d %d %d\n", l, r, c);
    }
    fclose(f);
    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
}

int main() {
    sid = 1, pid = 0;
    L = 1, N = 30000;
    gen(1.0);
    L = 2, N = 30000;
    gen(1.0);
    L = 20, N = 1;
    gen(1.0);
    L = 20, N = 2;
    gen(1.0), gen(1.0), gen(1.0), gen(1.0);
    L = 20, N = 20;
    gen(1.0), gen(1.0), gen(1.0), gen(1.0);
    L = 20, N = 30000;
    gen(1.0);

    sid = 2, pid = 0;
    L = 1, N = 1;
    gen(0.0), gen(1.0);
    L = 2, N = 1;
    gen(0.0), gen(1.0);
    L = 1e9, N = 1;
    gen(0.0), gen(1.0);
    L = 1, N = 2;
    gen(0.0), gen(0.5), gen(1.0);
    L = 1, N = 20;
    gen(0.0), gen(0.1), gen(0.5), gen(0.9), gen(1.0);
    L = 1e9, N = 20;
    gen(0.0), gen(0.1), gen(0.5), gen(0.9), gen(1.0);
    gen_bad(), gen_bad();
    
    sid = 3, pid = 0;
    L = 1e9, N = 30000;
    gen(1.0), gen(1.0), gen(1.0), gen(1.0), gen(1.0);

    sid = 4, pid = 0;
    L = 1e9, N = 30000;
    gen(0.0), gen(0.1), gen(0.5), gen(0.9), gen(1.0);
    gen(0.1), gen(0.5), gen(0.9);
    gen_bad(), gen_bad(), gen_bad(), gen_bad();
    
    return 0;
}