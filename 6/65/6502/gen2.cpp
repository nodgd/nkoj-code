#include <bits/stdc++.h>

using namespace std;

void run() {
    freopen("data/data11.in", "w", stdout);
    int N = 1000000 - 40;
    printf("%d\n", N);
    for (int i = 1; i <= N; i ++) {
        int a = (rand() >> 7 & 0) + 1;
        printf("%d%c", a, i < N ? ' ' : '\n');
    }
    for (int i = 2; i <= N; i ++) {
        int j = i - 1 - rand() % 2;
        j = max(j, 1);
        printf("%d%c", j, i < N ? ' ' : '\n');
    }
    fclose(stdout);
}

int main() {
    srand(time(0));
    for (int i = 1; i <= 1e9; i += rand());
    for (int T = 1; ; T ++) {
        int ans;
        run();
        system("my-1.exe < data/data11.in > my-1.out");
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