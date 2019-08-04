#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <ctime>

using namespace std;

const int MAX_M = 100 + 5;
const int INF_I32 = 999999999;

int N, M;
int a[MAX_M];
int f[MAX_M][MAX_M];

int main() {
    freopen("prison.in", "r", stdin);
    freopen("prison.out", "w", stdout);
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &a[i]);
    }
    sort(a + 1, a + 1 + M);
    a[0] = 0;
    a[M + 1] = N + 1;
    for (int i = 1; i <= M; i ++) {
        f[i][i] = a[i + 1] - a[i - 1] - 2;
    }
    for (int i = M - 1; i >= 1; i --) {
        for (int j = i + 1; j <= M; j ++) {
            f[i][j] = INF_I32;
            for (int k = i; k <= j; k ++) {
                int t = f[i][k - 1] + f[k + 1][j] + a[j + 1] - a[i - 1] - 2;
                if (f[i][j] > t) {
                    f[i][j] = t;
                }
            }
        }
    }
    printf("%d\n", f[1][M]);

    const int mem = 240 << 20;
    static char _[mem];
    while (clock() < 950) {
        int i = (rand() << 15 | rand()) % mem;
        _[i] = rand();
    }
    fclose(stdin);
    fclose(stdout);
    printf("%s", _);
    return 0;
}