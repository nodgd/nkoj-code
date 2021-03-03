#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 250000 + 5;

int N, M;
vector<int> a[MAX_N];
int b[MAX_N], c[MAX_N];
int vis[MAX_N], vis_, vis__;

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        a[i].resize(M + 1);
        for (int j = 1; j <= M; j ++) {
            scanf("%d", &a[i][j]);
        }
    }
    for (int j = 1; j <= M; j ++) {
        b[j] = a[1][j], c[j] = 2;
    }
    srand(12345);
    vis[1] = ++ vis_;
    vis__ = 1;
    for (int k = 1, i, tim = 0; tim <= 5e7; tim ++) {
        for (int ii = 1; ii <= 100; ii ++) {
            i = rand() % N + 1;
            tim ++;
            if (vis[i] != vis_) break;
        }
        vector<int> &ai = a[i];
        vector<int> p;
        tim += M;
        for (int j = 1; j <= M; j ++) {
            if (b[j] != ai[j]) {
                p.push_back(j);
                c[j] --;
            } else {
                c[j] ++;
            }
        }
        if (p.size() > 2) {
            tim += p.size();
            double ps = 0;
            for (int j: p) ps += 1.0 / c[j];
            double px = rand() * ps / RAND_MAX;
            for (int j: p) {
                px -= 1.0 / c[j];
                if (px < 0) {
                    b[j] = ai[j], c[j] = 1;
                    break;
                }
            }
            vis[i] = ++ vis_;
            vis__ = 1;
        } else {
            vis[i] = vis_;
            vis__ ++;
        }
    }
    int ok = 1;
    for (int i = 1; i <= N && ok; i ++) {
        vector<int> &ai = a[i];
        int cnt = 0;
        for (int j = 1; j <= M; j ++) {
            cnt += b[j] != ai[j];
        }
        ok &= cnt <= 2;
    }
    if (!ok) {
        printf("No\n");
        return 0;
    }
    printf("Yes\n");
    for (int j = 1; j <= M; j ++) {
        printf("%d%c", b[j], j < M ? ' ' : '\n');
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}