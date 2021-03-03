#include <bits/stdc++.h>

using namespace std;

int cnt[200000005];

int main() {
    srand(time(0));

    int X = 10000;
    int z = 0;
    for (int x = 1; x <= X; x ++) {
        for (int y = 1; y <= X; y ++) {
            if (++ cnt[x * x + y * y] > cnt[z]) {
                z = x * x + y * y;
            }
        }
    }
    printf("%d %d\n", z, cnt[z]);

    vector<pair<int,int>> p;
    for (int x = 0; x * x <= z; x ++) {
        int y = sqrt(z - x * x);
        if (x * x + y * y == z) {
            p.push_back(make_pair(x, y));
            // if (y) p.push_back(make_pair(x, -y));
            // if (x) p.push_back(make_pair(-x, y));
            if (x && y) p.push_back(make_pair(-x, -y));
        }
    }
    random_shuffle(p.begin(), p.end());


    freopen("data4.in", "w", stdout);
    int N = min(100, (int)p.size());
    printf("%d\n", N);
    for (int i = 0; i < N; i ++) {
        printf("%d %d\n", p[i].first, p[i].second);
    }
    return 0;
}