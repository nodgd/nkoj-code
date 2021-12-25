#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 200000 + 5;

int N;
int a[MAX_N], pa[MAX_N];
int lpr[MAX_N], lne[MAX_N];
vector<int> eh[MAX_N], el[MAX_N];
int ans;

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        pa[a[i]] = i;
    }

    set<pair<int,int>> s;
    s.insert(make_pair(0, 0));
    s.insert(make_pair(N + 1, 0));
    for (int i = 1; i <= N; i ++) {
        auto it = s.lower_bound(make_pair(a[i], i));
        if (it->second) {
            lne[i] = it->second;
            el[lne[i]].push_back(i);
        }
        it --;
        if (it->second) {
            lpr[i] = it->second;
            eh[lpr[i]].push_back(i);
        }
        // printf("i=%d, lpr=%d, lne=%d\n", i, lpr[i], lne[i]);
        s.insert(make_pair(a[i], i));
    }

    set<pair<int,char>> f;
    f.insert(make_pair(0, '.'));
    f.insert(make_pair(N + 1, '.'));
    auto push = [&f] (int i, char c) -> void {
        auto it = f.lower_bound(make_pair(i, c));
        char r = it->second, l = (-- it)->second;
        if (l != 'H' && c == 'H' && r == 'L') ans ++;
        if (l == 'H' && c == 'L' && r != 'L') ans ++;
        f.insert(make_pair(i, c));
    };
    auto pop = [&f] (int i, char c) -> void {
        f.erase(make_pair(i, c));
        auto it = f.lower_bound(make_pair(i, c));
        char r = it->second, l = (-- it)-> second;
        if (l != 'H' && c == 'H' && r == 'L') ans --;
        if (l == 'H' && c == 'L' && r != 'L') ans --;
    };
    // auto debug = [&f] () -> void {
    //     for (auto t: f) {
    //         printf("(%d,%c)", t.first, t.second);
    //     }
    //     printf("\n");
    // };

    for (int i = 1; i <= N; i ++) {
        if (!lpr[i]) push(i, 'H');
    }
    // debug();
    printf("%d\n", ans);
    for (int x = 1; x <= N; x ++) {
        int i = pa[x];
        pop(i, 'H');
        for (int j: eh[i]) push(j, 'H');
        for (int j: el[i]) pop(j, 'L');
        push(i, 'L');
        // debug();
        printf("%d\n", ans);
    }
    return 0;
}