#include <bits/stdc++.h>

using namespace std;

void run() {
    freopen("data/data14.in", "w", stdout);
    int N = 524288 * 1.75;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = i <= 524288 ? 1 : i <= 524288 * 1.5 ? 2 : 8;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 1; i < N; i ++) {
        int j = i - (i & -i);
        printf("%d%c", j + 1, i < N ? ' ' : '\n');
    }
    fclose(stdout);
}

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    for (int T = 1; ; T ++) {
        int ans;
        run();
        system("my-1.exe < data/data14.in > my-1.out");
        FILE* f = fopen("my-1.out", "r");
        fscanf(f, "%d", &ans);
        fclose(f);
        fprintf(stderr, "T = %d, ans = %d\n", T, ans);
        if (ans > 20) {
            break;
        }
    }
    return 0;
}