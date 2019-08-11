#include <cstdio>
#include <cstring>

using namespace std;

const int MAX_LEN = 100 + 5;
const int MAX_N = 100 + 5;

int L, N;
char a[MAX_LEN];
char b[MAX_N][MAX_LEN];
int b_len[MAX_N];
int f[MAX_LEN];

int main() {
    scanf("%s", a);
    L = strlen(a);
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", b[i]);
        b_len[i] = strlen(b[i]);
    }
    f[0] = 0;
    for (int i = 1; i <= L; i ++) {
        f[i] = 999999999;
        for (int j = 1; j <= N; j ++) {
            if (i >= b_len[j] && f[i] > f[i - b_len[j]] + 1 && strncmp(a + i - b_len[j], b[j], b_len[j]) == 0) {
                f[i] = f[i - b_len[j]] + 1;
            }
        }
    }
    printf("%d\n", f[L]);
    return 0;
}