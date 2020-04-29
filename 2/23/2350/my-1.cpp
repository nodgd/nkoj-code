#include <bits/stdc++.h>

using namespace std;

const int MAX_M = 1000 + 5;

int Q, N, M;
int ex[MAX_M], ey[MAX_M];
int fath[MAX_M], dis[MAX_M];

int get_fath(int i) {
    if (fath[i] != i) {
        int f = fath[i];
        fath[i] = get_fath(f);
        dis[i] ^= dis[f];
    }
    return fath[i];
}

int main() {
    scanf("%d", &Q);
    while (Q --) {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= M; i ++) {
            scanf("%d%d", &ex[i], &ey[i]);
            swap(ex[i], ex[i] < ey[i] ? ex[i] : ey[i]);
            fath[i] = i;
            dis[i] = 0;
        }
        bool ok = true;
        for (int i = 1; i <= M && ok; i ++) {
            for (int j = i + 1; j <= M; j ++) {
                if (ex[i] < ex[j] && ex[j] < ey[i] && ey[i] < ey[j] ||
                    ex[j] < ex[i] && ex[i] < ey[j] && ey[j] < ey[i]) {
                    int ii = get_fath(i);
                    int jj = get_fath(j);
                    if (ii != jj) {
                        fath[ii] = jj;
                        dis[ii] = dis[i] ^ dis[j] ^ 1;
                    } else if (dis[i] ^ dis[j] ^ 1) {
                        ok = false;
                        break;
                    }
                }
            }
        }
        printf(ok ? "true\n" : "false\n");
    }
    return 0;
}