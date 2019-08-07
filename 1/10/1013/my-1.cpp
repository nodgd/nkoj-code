#include <cstdio>

const int MAX_N = 3200 + 5;
const int MAX_M = 60 + 5;

int N, M;
int av[MAX_M], aw[MAX_M], aq[MAX_M];
int son[MAX_M], bro[MAX_M];
int f[MAX_N];

int main() {
    scanf("%d%d", &N, &M);
    N /= 10;
    for (int i = 1; i <= M; i ++) {
        scanf("%d%d%d", &av[i], &aw[i], &aq[i]);
        aw[i] *= av[i];
        av[i] /= 10;
        if (aq[i] != 0) {
            bro[i] = son[aq[i]];
            son[aq[i]] = i;
        }
    }
    for (int i = 1; i <= M; i ++) {
        if (aq[i] != 0) {
            continue;
        }
        int i1 = son[i];
        int i2 = bro[i1];
        for (int j = N; j >= av[i]; j --) {
            int tmp = f[j - av[i]] + aw[i];
            if (f[j] < tmp) {
                f[j] = tmp;
            }
            if (i1 != 0 && j >= av[i] + av[i1]) {
                int tmp = f[j - av[i] - av[i1]] + aw[i] + aw[i1];
                if (f[j] < tmp) {
                    f[j] = tmp;
                }
            }
            if (i2 != 0 && j >= av[i] + av[i2]) {
                int tmp = f[j - av[i] - av[i2]] + aw[i] + aw[i2];
                if (f[j] < tmp) {
                    f[j] = tmp;
                }
            }
            if (i2 != 0 && j >= av[i] + av[i1] + av[i2]) {
                int tmp = f[j - av[i] - av[i1] - av[i2]] + aw[i] + aw[i1] + aw[i2];
                if (f[j] < tmp) {
                    f[j] = tmp;
                }
            }
        }
    }
    printf("%d\n", f[N]);
    return 0;
}