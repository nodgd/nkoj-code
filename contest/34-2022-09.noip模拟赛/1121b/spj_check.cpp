#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int N, V, K;
int al[MAX_N], ar[MAX_N], av[MAX_N << 1], af[MAX_N];

int main(int argc, char* argv[]) {
    if (argc != 3) {
        return printf("argc != 3\n"), 0;
    }
    FILE *fin = fopen(argv[1], "r");
    FILE *fout = fopen(argv[2], "r");
    if (!fin || !fout) {
        return printf("file error\n"), 0;
    }

    fscanf(fin, "%d", &N);
    for (int i = 1; i <= N; i ++) {
        fscanf(fin, "%d%d", &al[i], &ar[i]);
        av[++ V] = al[i];
        av[++ V] = ++ ar[i];
    }
    sort(av + 1, av + 1 + V);
    V = unique(av + 1, av + 1 + V) - av - 1;
    for (int i = 1; i <= N; i ++) {
        al[i] = lower_bound(av + 1, av + 1 + V, al[i]) - av;
        ar[i] = lower_bound(av + 1, av + 1 + V, ar[i]) - av;
    }

    if (fscanf(fout, "%d", &K) != 1) {
        return printf("read K error\n"), 0;
    }
    for (int x, la = 0, cnt; fscanf(fout, "%d", &x) == 1; la = x) {
        if (x <= la) {
            return printf("not increasing\n"), 0;
        }
        cnt = 0;
        for (int i = 1; i <= N; i ++) {
            // printf("x=%d, al=%d,ar=%d\n", x, av[al[i]], av[ar[i]] - 1);
            if (av[al[i]] <= x && x < av[ar[i]]) {
                cnt ++, af[i] ++;
            }
        }
        if (!cnt) {
            return printf("%d out of cover\n", x), 0;
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (af[i] < 1 || af[i] > K) {
            return printf("[%d,%d] contains %d\n", av[al[i]], av[ar[i]] - 1, af[i]);
        }
    }
    return printf("ok\n"), 0;
}