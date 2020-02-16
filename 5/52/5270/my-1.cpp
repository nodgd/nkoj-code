#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

struct Vec3d {
    int x, y, z;
    inline void read() {
        scanf("%d%d%d", &x, &y, &z);
    }
};

inline bool cmp1(const Vec3d &a, const Vec3d &b) {
    return a.x != b.x ? a.x < b.x : a.y != b.y ? a.y < b.y : a.z < b.z;
}

inline bool cmp2(const Vec3d &a, const Vec3d &b) {
    return a.x < b.x && a.y < b.y && a.z < b.z;
}

int N;
Vec3d a[MAX_N];
int f[MAX_N], ans;
int lin[MAX_N], vis[MAX_N], vis_;

int hungary(int i) {
    for (int j = i - 1; j >= 1; j --) {
        if (cmp2(a[j], a[i]) && vis[j] != vis_) {
            vis[j] = vis_;
            if (!lin[j] || hungary(lin[j])) {
                lin[j] = i;
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        a[i].read();
    }
    sort(a + 1, a + 1 + N, cmp1);
    for (int i = 1; i <= N; i ++) {
        f[i] = 1;
        for (int j = i - 1; j >= 1; j --) {
            if (cmp2(a[j], a[i]) && f[i] <= f[j]) {
                f[i] = f[j] + 1;
            }
        }
        ans = ans < f[i] ? f[i] : ans;
    }
    printf("%d\n", ans);
    ans = 0;
    for (int i = 1; i <= N; i ++) {
        vis_ ++;
        ans += hungary(i);
    }
    printf("%d\n", N - ans);
    return 0;
}