#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;

int N, id[MAX_N];
int fath[MAX_N], siz[MAX_N];
set<int> fs[MAX_N];
long long f[MAX_N];

bool check() {
    for (int i = 2; i <= N; i ++) {
        if (fath[i] < 1 || fath[i] >= i) {
            return false;
        }
    }
    f[1] = 0;
    for (int i = 2; i <= N; i ++) {
        f[1] += siz[i];
    }
    for (int i = 2; i <= N; i ++) {
        f[i] = f[fath[i]] + N - siz[i] * 2;
    }
    sort(f + 1, f + 1 + N);
    return unique(f + 1, f + 1 + N) - f - 1 != N;
}

int main(int argc, char** argv) {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand() % 0xffff);
    assert(argc >= 2);
    int T = atoi(argv[1]);
    assert(1 <= T && T <= 10);
    static char buf[100];
    sprintf(buf, "signal/signal%d.in", T);
    freopen(buf, "w", stdout);

    N = T == 1 ? 7 : 
        T == 2 ? 19 :
        T <= 4 ? 200 - rand() % 10 :
        T <= 6 ? 1000 - rand() % 10 :
        100000 - rand() % 10;
    int B = T <= 6 ? 4 :
            T == 7 ? 2 :
            T == 8 ? 3 :
            T == 9 ? 4 :
            4;

    int round = 0;
    do {
        fprintf(stderr, "gen:[%d]\n", ++ round);
        int n = 1;
        siz[1] = N;
        fs[1].clear();
        for (int i = 2; i <= N; i += siz[i]) {
            // fprintf(stderr, "i=%d, (%d), ", i, N - i + 1);
            do {
                siz[i] = rand() % (N / B) + 1;
                if (N - i + 1 > 20) siz[i] = max(siz[i], 10);
                if (N - i + 1 <= N / B && !fs[1].count(N - i + 1)) siz[i] = N - i + 1;
            } while (siz[i] > N - i + 1 || fs[1].count(siz[i]));
            fath[i] = 1;
            fs[1].insert(siz[i]);
            fs[i].clear();
            // fprintf(stderr, "siz=%d\n", siz[i]);
            if (i > N) {
                for (int j = i + 1; j < i + siz[i]; j ++) {
                    fath[j] = j - 1;
                    siz[j] = i + siz[i] - j;
                }
            } else {
                for (int j = i + 1; j < i + siz[i]; j += siz[j]) {
                    // fprintf(stderr, "    j=%d, (%d), ", j, i + siz[i] - j);
                    do {
                        siz[j] = rand() % (N / B / 2) + 1;
                        if (i + siz[i] - j > 20) siz[j] = max(siz[j], 10);
                        if (i + siz[i] - j <= N / B / 2 && !fs[i].count(i + siz[i] - j)) siz[j] = i + siz[i] - j;
                    } while (siz[j] > i + siz[i] - j && fs[i].count(siz[j]));
                    fath[j] = i;
                    fs[i].insert(siz[j]);
                    // fprintf(stderr, "siz=%d\n", siz[j]);
                    for (int k = j + 1; k < j + siz[j]; k ++) {
                        fath[k] = k - 1;
                        siz[k] = j + siz[j] - k;
                    }
                }
            }
        }
    } while (check());
    for (int k = 1; k <= 5; k ++) {
        for (int i = 1; i <= N; i ++) {
            int j = rand() % i + 1;
            swap(f[i], f[j]);
        }
    }
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        if (T == 10) f[i] += 1;
        printf("%lld\n", f[i]);
    }
    return 0;
}