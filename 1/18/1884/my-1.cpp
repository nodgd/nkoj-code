#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1000 + 5;

int N;
struct Pair {
    int a, b;
} p[MAX_N];

struct Bigint {
    int len, x[4000 + 5];
    Bigint() : len(0) {
        memset(x, 0, sizeof(x));
    }
    void operator = (int y) {
        for (int i = 1; i <= len; i ++) {
            x[i] = 0;
        }
        for (len = 0; y; x[++ len] = y % 10, y /= 10);
    }
    void operator *= (int y) {
        for (int i = 1, ov = 0; i <= len || ov; i ++) {
            ov = ov + x[i] * y;
            x[i] = ov % 10;
            ov /= 10;
            len = max(len, i);
        }
    }
    void operator /= (int y) {
        for (int i = len; i >= 1; i --) {
            x[i - 1] += x[i] % y * 10;
            x[i] /= y;
        }
        x[0] = 0;
        for (; len && !x[len]; len --);
    }
    bool operator < (const Bigint &t) const {
        if (len != t.len) {
            return len < t.len;
        }
        for (int i = len; i >= 1; i --) {
            if (x[i] != t.x[i]) {
                return x[i] < t.x[i];
            }
        }
        return false;
    }
    void print() const {
        if (len == 0) {
            printf("0");
        }
        for (int i = len; i >= 1; i --) {
            printf("%d", x[i]);
        }
    }
};

bool cmp(const Pair &u, const Pair &v) {
    return max(v.b, u.a * u.b) < max(u.b, v.a * v.b);
}

int main() {
    scanf("%d", &N);
    for (int i = 0; i <= N; i ++) {
        scanf("%d%d", &p[i].a, &p[i].b);
    }
    sort(p + 1, p + 1 + N, cmp);
    Bigint ans, res, tmp;
    res = p[0].a;
    for (int i = 1; i <= N; i ++) {
        tmp = res;
        tmp /= p[i].b;
        if (ans < tmp) ans = tmp;
        res *= p[i].a;
    }
    ans.print();
    printf("\n");
    return 0;
}