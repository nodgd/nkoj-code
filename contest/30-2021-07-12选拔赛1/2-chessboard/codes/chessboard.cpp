// 利用性质 并查集去重
#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 3000 + 5;
const int MAX_N2 = 3000 * 3000 + 5;

int N, M, ans;
char a[MAX_N][MAX_N];
int row[MAX_N], col[MAX_N];
int K, px[MAX_N], py[MAX_N];
int fath[MAX_N2];

int get_fath(int x) {
    return fath[x] == x ? x : fath[x] = get_fath(fath[x]);
}
void merge(int x, int y) {
    fath[get_fath(x)] = get_fath(y);
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        scanf("%s", a[i] + 1);
        for (int j = 1; j <= M; j ++) {
            if (a[i][j] == '#') {
                row[i] ++, col[j] ++;
            }
        }
    }
    for (int i = 1; i <= N * M; i ++) {
        fath[i] = i;
    }
    for (int i = 1; i <= N; i ++) {
        int x = 0;
        for (int j = 1; j <= M; j ++) {
            if (col[j] == (a[i][j] == '#')) {
                int y = (i - 1) * M + j;
                if (x) merge(x, y);
                x = y;
            }
        }
    }
    for (int j = 1; j <= M; j ++) {
        int x = 0;
        for (int i = 1; i <= N; i ++) {
            if (row[i] == (a[i][j] == '#')) {
                int y = (i - 1) * M + j;
                if (x) merge(x, y);
                x = y;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (row[i] == 1) {
            for (int j = 1; j <= M; j ++) {
                if (col[j] == 1 && a[i][j] == '#') {
                    K ++, px[K] = i, py[K] = j;
                }
            }
        }
    }
    for (int i = 1; i <= K; i ++) {
        for (int j = i + 1; j <= K; j ++) {
            merge((px[i] - 1) * M + py[j], (px[j] - 1) * M + py[i]);
        }
    }
    for (int i = 1; i <= N * M; i ++) {
        ans += fath[i] == i;
    }
    printf("%d\n", ans);
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}