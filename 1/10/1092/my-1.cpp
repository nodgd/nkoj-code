#include <cstdio>

using namespace std;


int main() {
    int N = 0, M;
    const int MAX_N = 100 + 5;
    static int a[MAX_N][MAX_N];
    static bool b[MAX_N][MAX_N];
    scanf("%d", &M);
    for (int i = 1; i <= M; i ++) {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        N = N < x ? x : N;
        N = N < y ? y : N;
        a[x][y] = z;
        b[x][y] = z > 50;
    }
    for (int i = 1; i <= N; i ++) {
        b[i][i] = true;
    }
    while (true) {
        bool flag = false;
        for (int i = 1; i <= N; i ++) {
            for (int j = 1; j <= N; j ++) {
                if (!b[i][j]) {
                    int t = 0;
                    for (int k = 1; k <= N; k ++) {
                        if (b[i][k]) {
                            t += a[k][j];
                        }
                    }
                    if (t > 50) {
                        flag = true;
                        b[i][j] = true;
                    }
                } 
            }
        }
        if (!flag) {
            break;
        }
    }
    for (int i = 1; i <= N; i ++) {
        for (int j = 1; j <= N; j ++) {
            if (i != j && b[i][j]) {
                printf("%d %d\n", i, j);
            }
        }
    }
    return 0;
}