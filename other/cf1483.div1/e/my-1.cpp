#include <bits/stdc++.h>
 
using namespace std;
 
typedef long long i64;
 
i64 T, S, L, R, O;
 
i64 M = 56922903991885;
 
int ask(i64 x) {
    for (; L < x && S < x; ask(L));
    static char res[1 << 20];
    O ++;
    printf("? %lld\n", x);
    // fflush(stdout);
    // scanf("%s", res);
    res[1] = x <= M ? 'u' : x <= S ? 'r' : 'i';
 
    if (res[1] == 'u') {
        return S += x, 1;
    } else if (res[1] == 'r') {
        return S -= x, 0;
    } else {
        exit(0);
    }
}
 
int main() {
    scanf("%lld", &T);
    for (; T --; ) {
        S = 1, L = 0, R = 1e14;
        for (i64 x = 1; x << 1 <= R; x <<= 1) {
            if (ask(x)) {
                L = x;
            } else {
                R = min(R, x - 1);
                break;
            }
        }
        while (L < R) {
            if (L + 1 == R) {
                i64 x = (L + R + 1) / 2;
                if (ask(x)) {
                    L = x;
                } else {
                    R = x - 1;
                }
            } else {
                i64 x = (L + L + R + 1) / 3;
                i64 y = (L + R + R + 1) / 3;
                if (ask(x)) {
                    if (x < R) {
                        if (ask(y)) {
                            L = y;
                        } else {
                            L = x, R = y - 1;
                        }
                    } else {
                        L = x;
                    }
                } else {
                    R = x - 1;
                }
            }
        }
        printf("! %lld\n", L);
        fflush(stdout);
    }
    return 0;
}