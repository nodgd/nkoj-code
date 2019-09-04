#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {
    [&] () {
        int x = 0;
        FILE* f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
        for (int i = 0; i < 1e9; i += rand());
    } ();

    int T = 0;
    sscanf(argv[1], "%d", &T);
    int CN = T < 5 ? 30 : 300;
    int CA = 1000;

    int N = CN - rand() % (CN / 5);
    int n = pow(CN, 0.6) + 0.5;
    printf("n = %d\n", n);

    static int a[305], b[305];
    for (int i = 1; i <= n; i ++) {
        b[i] = rand() % CA + 1;
    }
    for (int i = 1; i <= N; i ++) {
        int j = rand() % n + 1;
        a[i] = b[j];
        if (rand() % (600 / CN) == 0) {
            a[i] = rand() % CA + 1;
        }
    }
    
    string fn = "data/data" + to_string(T) + ".in";
    FILE* f = fopen(fn.c_str(), "w");
    fprintf(f, "%d\n", N);
    for (int i = 1; i <= N; i ++) {
        fprintf(f, "%d%c", a[i], i < N ? ' ' : '\n');
    }
    fclose(f);

    static bool flag[1005];
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        ans += flag[a[i]];
        flag[a[i]] = true;
    }
    printf("ans1 = %d\n", ans);

    [&] () {
        const int MAX_N = 305;
        static int f[MAX_N][MAX_N][MAX_N];
        for (int k = 1; k <= N - 1; k ++) {
            for (int l = k; l >= 1; l --) {
                for (int r = k + 1; r <= N; r ++) {
                    if (a[l] == a[r]) {
                        f[k][l][r] = f[k][l + 1][r - 1] + 1;
                    } else {
                        f[k][l][r] = max(f[k][l + 1][r], f[k][l][r - 1]);
                    }
                }
            }
        }
        ans = 0;
        function<void(int, int)> solve = [&] (int l, int r) {
            int m = l + r >> 1;
            ans += f[m][l][r];
            if (l < m) {
                solve(l, m);
            }
            if (m + 1 < r) {
                solve(m + 1, r);
            }
        };
        solve(1, N);
    } ();
    printf("ans2 = %d\n", ans);

    f = fopen("gen.out", "w");
    fprintf(f, "%d\n", ans);
    fclose(f);

    fn = "my-1.exe < data/data" + to_string(T) + ".in > my-1.out";
    system(fn.c_str());
    f = fopen("my-1.out", "r");
    fscanf(f, "%d", &ans);
    fclose(f);
    printf("ans = %d\n", ans);

    return 0;
}
