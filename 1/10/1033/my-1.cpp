#include <cstdio>

const int MAX_W = 26 + 5;

int S, T, W;
char a[MAX_W];

int main() {
    scanf("%d%d%d", &S, &T, &W);
    scanf("%s", a + 1);
    char aS = 'a' + S - 1;
    char aT = 'a' + T - 1;
    for (int i = 1; i <= 5; i ++) {
        int j;
        a[W + 1] = aT + 1;
        for (j = W; j >= 1; j --) {
            if (a[j] + 1 != a[j + 1])
                break;
        }
        if (j == 0) {
            break;
        }
        a[j] ++;
        for (j ++; j <= W; j ++) {
            a[j] = a[j - 1] + 1;
        }
        a[W + 1] = 0;
        printf("%s\n", a + 1);
    }
    return 0;
}