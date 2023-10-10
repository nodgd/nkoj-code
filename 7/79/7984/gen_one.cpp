#include <bits/stdc++.h>

using namespace std;

mt19937 Rand;
const int MAX_N = 1000 + 5;

int main() {
    if (1) {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
            Rand.seed(x);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
    }

    int T = 10;
    printf("%d\n", T);
    for (int tid = 1; tid <= T; tid ++) {
        int N = 501;
        int M = N - 1 << 1;
        static int p[MAX_N];
        static pair<int,int> e1[MAX_N], e2[MAX_N];

        for (int i = 1; i <= N; i ++) p[i] = i;
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            e1[i - 1] = make_pair(p[j], p[i]);
        }
        shuffle(p + 1, p + 1 + N, Rand);
        for (int i = 2; i <= N; i ++) {
            int j = Rand() % (i - 1) + 1;
            e2[i - 1] = make_pair(p[j], p[i]);
        }
        
        shuffle(e1 + 1, e1 + N, Rand);
        shuffle(e2 + 1, e2 + N, Rand);
        if (tid != 10) {
            int x, y;
            do {
                x = Rand() % N + 1;
                y = Rand() % N + 1;
            } while (x != y);
            e2[1] = make_pair(x, y);
        }
        
        printf("%d %d\n", N, M);
        for (int i = 1; i < N; i ++) {
            int x = e1[i].first, y = e1[i].second;
            if (Rand() & 1) swap(x, y);
            printf("%d %d\n", x, y);
        }
        for (int i = 1; i < N; i ++) {
            int x = e2[i].first, y = e2[i].second;
            if (Rand() & 1) swap(x, y);
            printf("%d %d\n", x, y);
        }
    }
    return 0;
}