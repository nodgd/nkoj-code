#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

struct Fraction {
    int x, y;
    Fraction(int x_ = 0, int y_ = 1) : x(x_), y(y_) {}
};

inline i64 gcd(i64 a, i64 b) {
    for (i64 t; b; t = a, a = b, b = t % a);
    return a;
}
Fraction operator - (const Fraction &a, const Fraction &b) {
    i64 x = 1ll * a.x * b.y - 1ll * b.x * a.y;
    i64 y = 1ll * a.y * b.y, t = gcd(x, y);
    return Fraction(x / t, min(y / t, 1000000000ll));
}
bool operator == (const Fraction &a, const Fraction &b) {
    return 1ll * a.x * b.y - 1ll * b.x * a.y == 0;
}
bool operator < (const Fraction &a, const Fraction &b) {
    return 1ll * a.x * b.y - 1ll * b.x * a.y < 0;
}

int n, v[20];
int ans_, ans[20];
void update(Fraction &a) {
    if (a.x != 1) return;
    v[n] = a.y;
    if (ans_ && [] () -> bool {
        for (int i = n; i >= 1; i --) {
            if (v[i] != ans[i]) return ans[i] < v[i];
        }
        return 1;
    } ()) return;
    for (int i = ans_ = 1; i <= n; i ++) ans[i] = v[i];
}
void dfs(Fraction a, int i) {
    if (i == n) return update(a);
    int vl = max((a.y - 1) / a.x + 1, v[i - 1] + 1);
    int vr = a.y / a.x * (n - i + 1);
    if (Fraction(n - i + 1, vl) < a) return;
    for (v[i] = vl; v[i] <= vr; v[i] ++) {
        dfs(a - Fraction(1, v[i]), i + 1);
    }
}
int main() {
    Fraction a;
    scanf("%d%d", &a.x, &a.y);
    for (n = 0; !ans_; ) n ++, dfs(a, 1);
    for (int i = 1; i <= n; i ++) {
        printf("%d%c", ans[i], i < n ? ' ' : '\n');
    }
    return 0;
}