#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand;
const int MAX_N = 1000 + 5;
int a[MAX_N];

int main() {
    Rand.seed(0x919a);
    for (int pid = 1; pid <= 10; pid ++) {
        int N, K, M, A;
        N = pid <= 3 ? 100 :
            pid <= 5 ? 1000 : 
            1000;
        N -= Rand() % (N / 10);
        K = pid <= 3 ? 100 :
            pid <= 5 ? 1000 :
            1000000;
        K -= Rand() % (K / 10);
        M = [&] () {
            vector<int> m;
            const int n = 20;
            for (int i = 0; i <= n; i ++) {
                int x = Rand() % (K * N - K + 1) + K;
                m.push_back(x);
            }
            sort(m.begin(), m.end());
            return m[n >> 1];
        } ();
        A = 1e9;
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % A + 1;
        }
        sort(a + 1, a + 1 + N);
        for (int i = 1; i <= 10; i ++) {
            int l, r;
            do {
                l = Rand() % N + 1;
                r = l + 1 + Rand() % 5;
            } while (r > N);
            shuffle(a + l, a + r + 1, Rand);
        }

        static char fn[100];
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");

        fprintf(f, "%d %d %d\n", N, K, M);
        for (int i = 1; i <= N; i ++) {
            if (pid == 6) a[i] = 1;
            if (pid == 7) a[i] = i;
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
        }
        fclose(f);
    }
    return 0;
}