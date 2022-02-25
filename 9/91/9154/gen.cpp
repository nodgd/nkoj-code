#include <bits/stdc++.h>

using namespace std;

int main() {
    mt19937_64 Rand(20220210);
    for (int pid = 1; pid <= 10; pid ++) {
        int N, K, Q, A;
        N = pid <= 1 ? 300 :
            pid <= 3 ? 3000 :
            pid <= 6 ? 30000 :
            300000;
        K = [&] () {
            if (pid == 2 || pid == 5 || pid == 9) {
                int n = sqrt(N);
                return n - Rand() % (n / 3);
            } else if (pid == 3 || pid == 6 || pid == 10) {
                int n = sqrt(N);
                int k = Rand() % (n / 3) + 2;
                return N / k + Rand() % n;
            } else if (pid & 1) {
                return Rand() % 10 + 1;
            } else {
                return Rand() % (N * 9 / 10) + N / 10;
            }
        } ();
        Q = pid == 1 ? 300 :
            pid == 2 ? 3000 :
            4 <= pid && pid <= 6 ? 30000 :
            300000;
        A = pid <= 2 ? 1000 :
            1e9;
        printf("pid=%d, N=%d,K=%d,Q=%d,A=%d\n", pid, N, K, Q, A);
        
        static int a[300000 + 5];
        if (A == 1000) {
            for (int i = 1; i <= N; i ++) {
                a[i] = Rand() % (A + 1);
            }
        } else {
            for (int i = 1; i <= N; i ++) {
                a[i] = Rand() % (A + A + 1) - A;
                if (i >= max(K + N / 10, N / 2) && Rand() % max(K / 3, 5) != 0) {
                    a[i] = Rand() % (A / N * 2 + 1) - A / N;
                }
            }
        }


        static char fn[100];
        sprintf(fn, "data/%d.in", pid);
        FILE *f = fopen(fn, "w");

        fprintf(f, "%d %d %d\n", N, K, Q);
        assert(1 <= K && K <= N);
        for (int i = 1; i <= N; i ++) {
            fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
            assert(-1e9 <= a[i] && a[i] <= 1e9);
        }
        int pos = Rand() % N + 1;
        for (int i = 1; i <= Q; i ++) {
            int l, r;
            while (1) {
                l = Rand() % N + 1;
                r = Rand() % N + 1;
                if (l > r) swap(l, r);
                if ((pid == 5 || pid == 8) && (l > pos || r < pos)) continue;
                if (Rand() % 1000 != 0 && r - l + 1 < K) continue;
                break;
            }
            assert(1 <= l && l <= r && r <= N);
            fprintf(f, "%d %d\n", l, r);
        }
        fclose(f);

        sprintf(fn, "std.exe < data/%d.in > data/%d.ans", pid, pid);
        system(fn);
    }
    return 0;
}