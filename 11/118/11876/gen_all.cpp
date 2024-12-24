#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11876);
int pid;
char fn[1000];

const int MAX_N = 50 + 5;

void gen_one(int N, int K, string Ty) {
    sprintf(fn, "data/%d.in", ++ pid);
    FILE *f = fopen(fn, "w");

    int A = 50;
    if (!K) K = Rand() % A + 1;
    static int a[MAX_N];
    if (Ty == "no") {
        N = 2;
        K = Rand() % (A - 1) + 2;
        do {
            a[1] = Rand() % A + 1;
            a[2] = Rand() % A + 1;
        } while (a[1] > a[2] && a[2] + K > a[1]);
    } else if (Ty == "bad") {
        for (int i = 1; i <= N; i ++) {
            a[i] = i & 1 ? A : 1;
        }
    } else if (Ty == "simu") {
        auto simu_back = [&] (int i) {
            assert(1 <= i && i < N);
            a[i] -= K;
            swap(a[i], a[i + 1]);
            int t = a[1], m = 0;
            for (int i = 1; i <= N; i ++) {
                t = min(t, a[i]);
            }
            for (int i = 1; i <= N; i ++) {
                a[i] = a[i] - t + 1;
                m = max(m, a[i]);
            }
            return m;
        };
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % N + 1;
        }
        sort(a + 1, a + 1 + N);
        int mx = 0;
        for (int j = 1; j <= 1e5; j ++) {
            int i = Rand() % (N - 1) + 1;
            mx = simu_back(i);
        }
        while (mx > A) {
            for (int i = 1; i <= N; i ++) {
                if (a[i] == mx) {
                    if (i < N) {
                        mx = simu_back(i);
                        break;
                    } else if (i == N) {
                        for (int j = N - 1; j >= 1; j --) {
                            mx = simu_back(j);
                        }
                    }
                }
            }
        }
    } else {
        for (int i = 1; i <= N; i ++) {
            a[i] = Rand() % A + 1;
            if (Ty == "incp" || Ty == "decp") a[i] = i;
        }
        if (Ty == "inc" || Ty == "incp") sort(a + 1, a + 1 + N);
        if (Ty == "dec" || Ty == "decp") sort(a + 1, a + 1 + N, greater<int>());
    }

    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        assert(1 <= a[i] && a[i] <= A);
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);
    sprintf(fn, "std.exe < data/%d.in > data/%d.out", pid, pid);
    system(fn);
}

int main() {
    gen_one(2, 1, "rand");
    gen_one(2, 5, "rand");
    gen_one(2, 0, "no");
    gen_one(2, 50, "no");
    gen_one(3, 50, "rand");
    gen_one(5, 0, "rand");
    gen_one(50, 1, "bad");
    gen_one(50, 3, "bad");
    gen_one(50, 0, "bad");
    gen_one(50, 0, "inc");
    gen_one(50, 0, "inc");
    gen_one(50, 0, "incp");
    gen_one(50, 50, "incp");
    gen_one(50, 0, "dec");
    gen_one(50, 0, "dec");
    gen_one(50, 0, "decp");
    gen_one(50, 50, "decp");
    gen_one(50, 0, "rand");
    gen_one(50, 0, "simu");
    gen_one(50, 0, "simu");
    return 0;
}