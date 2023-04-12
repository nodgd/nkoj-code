#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(103c);
int pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 500000 + 5;

int N, Q;
i64 A, a[MAX_N];

void gen_one(int N_, int Q_, int Ty = 0) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");
    N = N_, Q = Q_;
    A = 1e18;
    for (int i = 1; i <= N; i ++) {
        a[i] = Rand() % (A + 1);
    }
    vector<int> pos;
    pos.insert(1);
    if (Ty == 0) {
        for (int i = 2; i <= 20; i ++) {
            int p = Rand() % N + 1;
            pos.insert(p);
        }
        sort(pos.begin(), pos.end());
        for (int k = 1; k < (int)pos.size(); k ++) {
            int p = pos[k - 1], q = pos[k];
            i64 x = Rand() % (A + 1);
            for (int j = 0; p + j < q && q + j <= N; j ++) {
                a[q + j] = a[p + j] ^ x;
            }
        }
    }
    fprintf(f, "%d %d\n", N, Q);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%lld%c", a[i], i < N ? ' ' : '\n');
    }
    for (int i = 1; i <= Q; i ++) {
        int l1, r1, l2, r2, l3, r3;
        



    }
    return 0;
}

int main() {
    gen_one(5000, 5000);
    gen_one(500000, 50000, 1);
    gen_one(500000, 50000);
    return 0;
}