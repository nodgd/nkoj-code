#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int N, M, X;
int fath[MAX_N], dep[MAX_N];
char zfa[MAX_N], str[MAX_N];
int nv, ver[MAX_N], fail[MAX_N];

void get_path(int x, int y) {
    static int ny, vy[MAX_N];
    nv = ny = 0;
    while (x != y) {
        if (dep[x] >= dep[y]) {
            ver[++ nv] = x;
            x = fath[x];
        } else {
            vy[++ ny] = y;
            y = fath[y];
        }
    }
    for (; ny; ny --) {
        ver[++ nv] = vy[ny];
    }
}
int main() {
    scanf("%d%d%d", &N, &M, &X);
    dep[1] = 1;
    for (int i = 2; i <= N; i ++) {
        scanf("%d", &fath[i]);
        dep[i] = dep[fath[i]] + 1;
    }
    scanf("%s", zfa + 2);
    for (int i = 1; i <= M; i ++) {
        int op, x, y;
        scanf("%d%d%d%s", &op, &x, &y, str + 1);
        get_path(x, y);
        assert(strlen(str + 1) == X);
        if (op == 1) {
            assert(nv == X);
            for (int i = 1; i <= nv; i ++) {
                zfa[ver[i]] = str[i];
            }
        } else {
            fail[1] = 0;
            for (int i = 2, j = 0; i <= X; i ++) {
                for (; j && str[i] != str[j + 1]; j = fail[j]);
                j += str[i] == str[j + 1];
                fail[i] = j;
            }
            int res = 0;
            for (int i = 1, j = 0; i <= nv; i ++) {
                for (; j && zfa[ver[i]] != str[j + 1]; j = fail[j]);
                j += zfa[ver[i]] == str[j + 1];
                if (j == X) res ++, j = fail[j];
            }
            printf("%d\n", res);
        }
    }
    return 0;
}