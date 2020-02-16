#include <stdio.h>
#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

i64 A, B;
vector<i64> ans;

bool is_prime(i64 x) {
    if (x < 2 || x > 2 && (~x & 1)) {
        return false;
    }
    for (register i64 i = 3; i * i <= x; i += 2) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    scanf("%lld%lld", &A, &B);
    ans.push_back(A);
    if (A != 2) {
        if (is_prime(A - 2)) {
            ans.push_back(2);
        } else if (is_prime(A + 2)) {
            ans.push_back(A + 2);
            ans.push_back(2);
        } else {
            printf("-1\n");
            return 0;
        }
    }
    if (B != 2) {
        if (is_prime(B - 2)) {
            ans.push_back(B);
        } else if (is_prime(B + 2)) {
            ans.push_back(B + 2);
            ans.push_back(B);
        } else {
            printf("-1\n");
            return 0;
        }
    }
    printf("%d\n", ans.size());
    for (i64 x: ans) {
        printf("%lld ", x);
    }
    printf("\n");
    return 0;
}