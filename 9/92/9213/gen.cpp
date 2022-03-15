#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 60000 + 5;

mt19937 Rand;

int N, L, B, M;
int b[MAX_N], bc[MAX_N];
int al[MAX_N], ar[MAX_N], ac[MAX_N];

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        Rand.seed(x);
    }

    N = 20;
    L = 20;

    B = N * 2;
    B = min(L, B);
    set<int> bs;
    for (int i = 1; i <= B; i ++) {
        do b[i] = Rand() % L + 1;
        while (bs.count(b[i]));
        bs.insert(b[i]);
    }
    sort(b + 1, b + 1 + B);
    while (1) {
        for (int i = 1; i < B; i ++) {
            bc[i] = Rand() % 3 - 1;
        }
        M = bc[0] = bc[B] = 0;
        for (int i = B; i >= 1; i --) {
            bc[i] -= bc[i - 1];
            M += abs(bc[i]);
        }
        // fprintf(stderr, "M=%d\n", M);
        if (M > N * 2) continue;
        break;
    }
    // for (int i = 1; i <= B; i ++) {
    //     fprintf(stderr, "%d%c", bc[i], i < B ? ',' : '\n');
    // }
    // fprintf(stderr, "M=%d\n", M);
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
            break;
        }
        // fprintf(stderr, "i=%d, l=%d, r=%d, c=%d\n", i, l, r, c);
        al[i] = b[l];
        ar[i] = b[r] - 1;
        ac[i] = c;
        M -= abs(bc[l]) + abs(bc[r]);
        bc[l] -= c, bc[r] += c;
        M += abs(bc[l]) + abs(bc[r]);
        // for (int i = 1; i <= B; i ++) {
        //     fprintf(stderr, "%d%c", bc[i], i < B ? ',' : '\n');
        // }
    }
    assert(M == 0);
    // freopen("input.txt", "w", stdout);
    printf("%d %d\n", N, L);
    int rate = Rand() % 101;
    for (int i = 1; i <= N; i ++) {
        int c = max(ac[i], 0);
        if (Rand() % 100 + 1 <= rate) c = -1;
        printf("%d %d %d\n", al[i], ar[i], c);
    }
    return 0;
}