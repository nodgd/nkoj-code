#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_H = 1000;

int N, Q;
int d[MAX_N];
vector<pair<int,int>> ans[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &d[i]);
    }
    for (int h = 0; h <= MAX_H; h ++) {
        int x = 0;
        for (int i = 1; i <= N; i ++) {
            x += d[i];
            x = min(x, h);
            x = max(x, 0);
        }
        if (ans[x].empty() || ans[x].back().second <= h - 2) {
            ans[x].push_back(make_pair(h, h));
        } else {
            ans[x].back().second = h;
        }
    }
    scanf("%d", &Q);
    for (int i = 1; i <= Q; i ++) {
        int y, k;
        scanf("%d", &y);
        if (ans[y].empty()) {
            printf("-1\n");
        } else {
            for (int i = 0, k = ans[y].size(); i < k; i ++) {
                pair<int,int> t = ans[y][i];
                if (t.second < MAX_H) {
                    printf("[%d,%d]%c", t.first, t.second, i + 1 < k ? ' ' : '\n');
                } else {
                    printf("[%d,inf]%c", t.first, i + 1 < k ? ' ' : '\n');
                }
            }
        }
    }
    return 0;
}