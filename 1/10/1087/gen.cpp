#include <cstdio>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    int N = 1000;
    int M = 1000;
    static char a[1000 + 5][1000 + 5];
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '0';
        }
    }
    for (int i = 2; i < N; i += 2) {
        for (int j = 1; j <= M; j ++) {
            a[i][j] = '2';
        }
        if (~i & 2) {
            a[i][1] = '0';
        } else {
            a[i][M] = '0';
        }
    }
    for (int j = 1; j <= M; j += 2) {
        if (j & 2) {
            a[N - 1][j] = '2';
        } else {
            a[N][j] = '2';
        }
    }
    a[1][1] = '1';
    a[N - 1][1] = '3';
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    for (int i = 1; i <= 100; i ++) {
        int x = rand() % N + 1;
        int y = rand() % M + 1;
        if (a[x][y] == '2') {
            a[x][y] = '0';
        }
    } 

    freopen("data8.in", "w", stdout);
    printf("%d %d\n", N, M);
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= M; j ++) {
            printf("%c%c", a[i][j], j < M ? ' ' : '\n');
        }
    }
    return 0;
}