#include <bits/stdc++.h>

using namespace std;

int a[45];

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    for (int T = 1; T <= 20; T ++) {
        int N = T <= 4 ? 16 :
                T <= 8 ? 22 :
                40;
        for (int i = 1; i <= N; i ++) {
            int j = rand() % i + 1;
            a[i] = a[j], a[j] = i;
        }
        for (int i = 1; i <= 100; i ++) {
            random_shuffle(a + 1, a + 1 + N);
        }
        if (T % 4 == 1) {
            sort(a + 1, a + 1 + N);
        } else if (T % 4 == 2) {
            sort(a + 1, a + 1 + N, greater<int>());
        } else if (T % 4 == 3) {
            for (int i = 1; i <= N; i ++) {
                int l, r;
                do {
                    l = rand() % N + 1;
                    r = rand() % N + 1;
                    if (l > r) swap(l, r);
                } while (r - l > 4);
                sort(a + l, a + r + 1);
            }
        }
        for (int i = 1; i <= N / 4; i ++) {
            int l = rand() % N + 1;
            int r = rand() % N + 1;
            if (l > r) swap(l, r);
            if (rand() % 1) {
                int t = a[l];
                for (int j = l; j < r; j ++) a[j] = a[j + 1];
                a[r] = t;
            } else {
                int t = a[r];
                for (int j = r; j > l; j --) a[j] = a[j - 1];
                a[l] = t;
            }
        }
        static char buf[100];
        sprintf(buf, "data/data%d.in", T);
        FILE *f = fopen(buf, "w");
        fprintf(f, "%d\n", N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        fclose(f);
    }
    return 0;
}