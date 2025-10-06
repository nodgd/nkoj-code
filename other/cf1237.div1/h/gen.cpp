#include <bits/stdc++.h>

using namespace std;

int main() {
    {
        int x = 0;
        FILE *f = fopen("gen.in", "r");
        if (f) {
            fscanf(f, "%d", &x);
            fclose(f);
        }
        f = fopen("gen.in", "w");
        fprintf(f, "%d\n", x + 1);
        fclose(f);
        srand(x);
    }
    for (int i = 1; i < 1e9; i += rand());
    freopen("datax.in", "w", stdout);
    int T = 1;
    int SN = 6;
    static int n[2005];
    for (int i = 1; i <= T; i ++) {
        n[i] += 2, SN -= 2;
    }
    for (int i = 1; i <= SN; i += 2) {
        int j = rand() % T + 1;
        n[j] += 2;
    }
    printf("%d\n", T);
    for (int i = 1; i <= T; i ++) {
        int N = n[i];
        static char a[4005], b[4005];
        for (int i = 1; i <= N; i ++) {
            a[i] = '0' + rand() % 2;
            b[i] = a[i];
        }
        a[N + 1] = b[N + 1] = 0;
        int M = rand() % (N * 5);
        for (int i = 1; i <= M; i ++) {
            int j = rand() % (N / 2) + 1 << 1;
            reverse(b + 1, b + 1 + j);
        }
        printf("%s\n%s\n\n", a + 1, b + 1);
    }
    return 0;
}