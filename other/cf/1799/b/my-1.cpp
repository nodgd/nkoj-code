#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100 + 5;

int T, N;
int a[MAX_N];
vector<pair<int,int>> op;

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        op.clear();
        int x = 1, y = 1;
        for (int i = 1; i <= N; i ++) {
            if (a[x] < a[i]) x = i;
            if (a[y] > a[i]) y = i;
        }
        if (a[x] == 1 && a[y] == 1) {
            printf("0\n");
        } else if (a[y] == 1) {
            printf("-1\n");
        } else {
            while (1) {
                x = 1, y = 1;
                for (int i = 1; i <= N; i ++) {
                    if (a[x] < a[i]) x = i;
                    if (a[y] > a[i]) y = i;
                }
                if (a[x] == a[y]) break;
                op.push_back(make_pair(x, y));
                a[x] = (a[x] - 1 + a[y]) / a[y];
            }
            printf("%d\n", (int)op.size());
            for (auto t: op) {
                printf("%d %d\n", t.first, t.second);
            }
        }
    }
    return 0;
}