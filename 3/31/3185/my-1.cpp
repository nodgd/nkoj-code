#include <bits/stdc++.h>

using namespace std;

const int N = 8;
char a[20], ax[20], ay[20], az[20];

void dfs(int i) {
    if (i > N) {
        printf("%s\n", a + 1);
        // for (int x = 1; x <= N; x ++) {
        //     for (int y = 1; y <= N; y ++) {
        //         printf("%c", y + '0' == a[x] ? '#' : '.');
        //     }
        //     printf("\n");
        // }
        return;
    }
    for (int j = 1; j <= N; j ++) {
        if (!ax[j] && !ay[i + j] && !az[i + N - j]) {
            a[i] = '0' + j;
            ax[j] = ay[i + j] = az[i + N - j] = 1;
            dfs(i + 1);
            ax[j] = ay[i + j] = az[i + N - j] = 0;
        }
    }
}

int main() {
    dfs(1);
    return 0;
}