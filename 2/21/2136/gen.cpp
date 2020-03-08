#include <bits/stdc++.h>

using namespace std;

int main() {
    {
        int x = 0;
        
    }
    for (int i = 1; i <= 1e9; i += rand());
    // for (int T = 0; T <= 0; T ++) {
    //     char fn[100];
    //     sprintf(fn, "data/data%d.in", T);
        char fn[100] = "datax.in";
        freopen(fn, "w", stdout);
        int N = 4;
        int M = 4;
        int X = 10;
        int Y = 0;
        int B = 11;
        printf("%d %d\n", N, M);
        for (int i = 1; i <= 2; i ++) {
            int x1, y1, x2, y2;
            while (true) {
                x1 = (rand() << 15 | rand()) % X - Y;
                y1 = (rand() << 15 | rand()) % X - Y;
                x2 = (rand() << 15 | rand()) % X - Y;
                y2 = (rand() << 15 | rand()) % X - Y;
                double d = sqrt(1ll * (x1 - x2) * (x1 - x2) + 1ll * (y1 - y2) * (y1 - y2));
                if (d > X * 0.4) {
                    break;
                }
            }
            printf("%d %d %d %d\n", x1, y1, x2, y2);
        }
        for (int i = 1; i <= N; i ++) {
            int a = (rand() << 15 | rand()) % B;
            double t = 1.0 * a / (B - 1);
            printf("%.7lf%c", t, i < N ? ' ' : '\n');
        }
        for (int i = 1; i <= M; i ++) {
            int a = (rand() << 15 | rand()) % B;
            double t = 1.0 * a / (B - 1);
            printf("%.7lf%c", t, i < M ? ' ' : '\n');
        }
    //     fclose(stdout);
    // }
    return 0;
}