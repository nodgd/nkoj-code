#include <bits/stdc++.h>

using namespace std;

typedef double f64;
const f64 PI = acos(-1);

int B;

int main() {
    for (B = 51; B <= 100; B += 2) {
        f64 a = -1, as = -1;
        int a_ = -1;
        for (int b_ = 0; b_ * 1e-6 * B < PI; b_ ++) {
            f64 b = b_ * 1e-6, bs = 0;
            for (int k = 0; k < B; k ++) {
                bs += abs(cos(b + k * PI / B));
            }
            bs = abs(bs * PI / (B << 1) - 1);
            if (as < bs) a = b, a_ = b_, as = bs;
        }
        printf("B=%3d    a=%.10lf(%.10lf), a_=%6d, as=%.10lf\n", B, a, PI / (B << 1), a_, as);
        fflush(stdout);
    }
    return 0;
}