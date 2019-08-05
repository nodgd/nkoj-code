#include <cstdio>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 1000000007;

int N;
int f[MAX_N];

int main() {
    scanf("%d", &N);
    f[0] = 1;
    for (int i = 1; i <= N; i ++) {
        int fi = 0;
        for (int k = 1, flag = 1, j; ; k ++, flag *= -1) {
            if (i < (j = k * (3 * k - 1) / 2)) {
                break;
            } else {
                fi += flag * f[i - j];
                fi -= fi >= P ? P : 0;
                fi += fi < 0 ? P : 0;
            }
            if (i < (j = k * (3 * k + 1) / 2)) {
                break;
            } else {
                fi += flag * f[i - j];
                fi -= fi >= P ? P : 0;
                fi += fi < 0 ? P : 0;
            }
        }
        f[i] = fi;
    }
    printf("%d\n", f[N]);
    return 0;
}