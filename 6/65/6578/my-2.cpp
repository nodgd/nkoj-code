#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int MAX_N = 5000 + 5;

long long ka, kb, kc;

struct Vec3d {
    int a, b, c;
    inline bool operator < (const Vec3d &y) const {
        return ka * a + kb * b + kc * c 
            >  ka * y.a + kb * y.b + kc * y.c;
    }
};

int N;
Vec3d x[MAX_N];
i64 ans[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d%d", &x[i].a, &x[i].b, &x[i].c);
    }
    for (ka = -1; ka <= 1; ka += 2) {
        for (kb = -1; kb <= 1; kb += 2) {
            for (kc = -1; kc <= 1; kc += 2) {//8种正负的情况
                sort(x + 1, x + 1 + N);
                i64 res = 0;
                for (int i = 1; i <= N; i ++) {
                    res += ka * x[i].a + kb * x[i].b + kc * x[i].c;
                    ans[i] = max(ans[i], res);
                }
            }
        }
    }
    for (int i = 1; i <= N; i ++) {
        printf("%lld\n", ans[i]);
    }
    return 0;
}