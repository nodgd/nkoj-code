#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 2000 + 5;

int N, a[MAX_N];
int ac[MAX_N], at[MAX_N], pos[MAX_N][4];
int gr[MAX_N], ma[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        at[i] = ac[a[i]] ++;
        pos[a[i]][at[i]] = i;
    }
    for (int x = 1; x <= N; x ++) {
        if (ac[x] == 2) {
            int p0 = pos[x][0];
            int p1 = pos[x][1];
            gr[p0] = 1;
            gr[p1] = 2;
            ma[p0] = p1;
            ma[p1] = p0;
        } else if (ac[x] == 4){
            int p0 = pos[x][0];
            int p1 = pos[x][1];
            int p2 = pos[x][2];
            int p3 = pos[x][3];
            gr[p0] = 1;
            gr[p1] = 1;
            gr[p2] = 2;
            gr[p3] = 2;
            ma[p0] = p2;
            ma[p1] = p3;
            ma[p2] = p0;
            ma[p3] = p1;
        }
    }
    for (int i = 1; i <= N; i ++) {
        if (ac[a[i]] == 4) {
            bool ok = true;
            int p0 = pos[a[i]][0];
            int p1 = pos[a[i]][1];
            int p2 = pos[a[i]][2];
            int p3 = pos[a[i]][3];
            for (int k = p1 + 1; k <= N; k ++) {
                if (a[k] != a[i] && gr[k] == 1 && ma[k] < p3) {
                    // printf("ok=false: p0=%d,p1=%d,p2=%d,p3=%d, k=%d,gr=%d,ma=%d\n",
                    //     p0, p1, p2, p3, k, gr[k], ma[k]);
                    ok = false;
                    break;
                }
            }
            for (int k = p2 - 1; k >= 1; k --) {
                if (a[k] != a[i] && gr[k] == 2 && ma[k] > p0) {
                    // printf("ok=false: p0=%d,p1=%d,p2=%d,p3=%d, k=%d,gr=%d,ma=%d\n",
                    //     p0, p1, p2, p3, k, gr[k], ma[k]);
                    ok = false;
                    break;
                }
            }
            if (ok) {
                gr[p0] = 1;
                gr[p1] = 1;
                gr[p2] = 2;
                gr[p3] = 2;
                ma[p0] = p2;
                ma[p1] = p3;
                ma[p2] = p0;
                ma[p3] = p1;
            } else {
                // printf("i=%d,a[i]=%d, ok=false\n", i, a[i]);
                gr[p0] = 1;
                gr[p1] = 2;
                gr[p2] = 1;
                gr[p3] = 2;
                ma[p0] = p1;
                ma[p1] = p0;
                ma[p2] = p3;
                ma[p3] = p2;
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%d", gr[i] - 1);
    }
    return 0;
}