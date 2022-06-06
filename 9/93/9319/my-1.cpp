#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 150000 + 5;

int N;
struct Node {
    int x, y, z;
} a[MAX_N];
bool cmp_by_x(const Node &u, const Node &v) {
    return u.x < v.x;
}
set<pair<int,int>> f, g;
pair<int,int> get_prev(int y, int z) {
    auto i1 = f.lower_bound(make_pair(y, z));
    auto p1 = i1 == f.begin() ? make_pair(0, 0) : *-- i1;
    auto i2 = g.lower_bound(make_pair(z, y));
    auto p2 = i2 == g.begin() ? make_pair(0, 0) : (--i2, make_pair(i2->second, i2->first));
    return p1.first + p1.second > p2.first + p2.second ? p1 : p2;
}
bool cmp_pair(const pair<int,int> &u, const pair<int,int> &v) {
    return u.first < v.first && u.second <= v.second || u.first <= v.first && u.second < v.second;
}
void maintain(int my, int mz) {
    for (; f.size() && cmp_pair(*f.begin(), make_pair(my, mz)); f.erase(f.begin()));
    for (; g.size() && cmp_pair(*g.begin(), make_pair(mz, my)); g.erase(g.begin()));
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%d", &a[i].x, &a[i].y, &a[i].z);
    }
    sort(a + 1, a + 1 + N, cmp_by_x);
    int ans = -1, my = 0, mz = 0;
    for (int i = 1, j = 1; i <= N; i ++) {
        for (; j < i && a[j].x < a[i].x; j ++) {
            if (f.find(make_pair(a[j].y, a[j].z)) != f.end()) continue;
            if (a[j].y < my && a[j].z > mz) mz = a[j].z;
            if (a[j].y > my && a[j].z < mz) my = a[j].y;
            auto p = get_prev(a[j].y, a[j].z);
            if (p.first < a[j].y && p.second > a[j].z) {
                my = a[j].y, mz = p.second;
                f.erase(p), g.erase(make_pair(p.second, p.first));
            } else if (p.first > a[j].y && p.second < a[j].z) {
                my = p.first, mz = a[j].z;
                f.erase(p), g.erase(make_pair(p.second, p.first));
            } else {
                f.insert(make_pair(a[j].y, a[j].z));
                g.insert(make_pair(a[j].z, a[j].y));
            }
            maintain(my, mz);
        }
        if (my > a[i].y && mz > a[i].z) {
            ans = max(ans, a[i].x + my + mz);
        }
    }
    printf("%d\n", ans);
    return 0;
}