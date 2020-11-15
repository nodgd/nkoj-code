#include <bits/stdc++.h>

using namespace std;

int main(int argc, char* argv[]) {
    srand(time(0));
    for (int i = 1; i < 1e9; i += rand());
    int T = atoi(argv[1]);
    static char buf[123];
    sprintf(buf, "data/data%d.in", T);
    freopen(buf, "w", stdout);
    int N = T == 1 ? 20 :
            T <= 3 ? 200 : 
            T <= 5 ? 2000 :
            200000;
    int M = N;
    (rand() % 1237 % 2 ? N : M) -= rand() % min(1000, N / 10 + 1);
    int x = (rand() << 15 | rand()) % N + 1;
    int y = (rand() << 15 | rand()) % N + 1;
    printf("%d %d %d %d\n", N, M, x, y);
    x = (rand() << 15 | rand()) % (N / 2) + 1 + N / 2;
    y = 0;
    for (int i = 1; i <= M; i ++) {
        do {
            if (T == 7) {
                y += rand() % 125 % 2 ? 1 : -1;
                y = min(y, 10);
                y = max(y, -10);
                if (x + y < 1 || x + y > N) y *= -1;
                x += y;
            } else {
                x = (rand() << 15 | rand()) % N + 1;
                if (T == 6 && 1.0 * N / 3 <= x && x <= 2.0 * N / 3) continue;
            }
        } while (0);
        printf("%d%c", x, i < M ? ' ' : '\n');
    }
    while (clock() < 1400);
    return 0;
}