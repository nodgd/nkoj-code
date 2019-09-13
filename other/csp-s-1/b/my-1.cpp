#include <bits/stdc++.h>

using namespace std;

typedef unsigned long long u64;

int main() {
    u64 a, b, i = 0;
    scanf("%llu", &a);
    set<u64> s;
    while (true) {
        printf("x[%llu] = %llu\n", i, a);
        if (a % 3 == 2 || s.find(a) != s.end()) {
            break;
        }
        s.insert(a);
        u64 t = ceil(sqrt(a)) + 0.1;
        if (a % 3 == 0) {
            t += t % 3 == 1;
            t += t % 3 == 2;
        } else {
            t += t % 3 == 0;
        }
        i += (t * t - a) / 3 + 1;
        a = t;
    }
    return 0;
}