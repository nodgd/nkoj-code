#include <bits/stdc++.h>

using namespace std;

typedef float f32;
const int MAX_N = 200000 + 5;
const int B = 79;
const f32 PI = acos(-1);

int N, p[MAX_N];
f32 x[MAX_N], y[MAX_N], z[MAX_N], ans[MAX_N];
bool cmp_by_z(int i, int j) { return z[i] < z[j]; }
int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) scanf("%f%f", &x[i] ,&y[i]), p[i] = i;
    for (int k = 0; k < B; k ++) {
        f32 c = cos(k * PI / B), s = sin(k * PI / B), l = 0, r = 0;
        for (int i = 1; i <= N; i ++) z[i] = x[i] * c + y[i] * s;
        sort(p + 1, p + 1 + N, cmp_by_z);
        for (int i = 1; i <= N; i ++) ans[p[i]] += z[p[i]] * (i * 2 - N);
        for (int i = 1; i <= N; i ++) l += z[p[i]], ans[p[i]] -= l;
        for (int i = N; i >= 1; i --) ans[p[i]] += r, r += z[p[i]];
    }
    for (int i = 1; i <= N; i ++) printf("%.4f\n", ans[i] * PI / (B << 1));
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}