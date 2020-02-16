#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef vector<i64> v64;

bool is_prime(i64 m) {
    if (m < 2) {
        return false;
    }
    for (i64 i = 2; i * i <= m; i ++) {
        if (m % i == 0) {
            return false;
        }
    }
    return true;
}

v64 solve(i64 a, i64 b) {
    if (a == 2) {
        if (is_prime(b - a)) {
            return v64({a, b});
        } else if (is_prime(b + 2)) {
            return v64({a, b + 2, b});
        } else if (is_prime(b - 2) && is_prime(b - 2 - a)) {
            return v64({a, b - 2, b});
        } else {
            return v64();
        }
    } else if (b == 2) {
        v64 tmp = solve(b, a);
        reverse(tmp.begin(), tmp.end());
        return tmp;
    } else {
        if (abs(a - b) == 2) {
            return v64({a, b});
        } else {
            v64 tmp1 = solve(a, 2);
            v64 tmp2 = solve(2, b);
            if (tmp1.empty() || tmp2.empty()) {
                return v64();
            }
            for (int i = 1; i < tmp2.size(); i ++) {
                tmp1.push_back(tmp2[i]);
            }
            return tmp1;
        }
    }
}

int main() {
    i64 a, b;
    scanf("%lld%lld", &a, &b);
    v64 ans = solve(a, b);
    if (ans.empty()) {
        printf("-1\n");
    } else {
        printf("%d\n", ans.size());
        for (i64 x: ans) {
            printf("%lld ", x);
        }
        printf("\n");
    }
    return 0;
}