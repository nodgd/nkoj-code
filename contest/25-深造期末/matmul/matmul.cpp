#include <bits/stdc++.h>

using namespace std;

int main() {
    int n = 100;
    for (int e = 1; e < n; e ++) {
        int ee = e <= 9 ? 10 : 100;
        for (int f = 1; f < n; f ++) {
            int ff = f <= 9 ? 10 : 100;
            for (int g = 1; g < n; g ++) {
                int gg = g <= 9 ? 10 : 100;
                for (int h = 1; h < n; h ++) {
                    int hh = h <= 9 ? 10 : 100;
                    int ab = (e - ee) * (h - ff) - f * g;
                    int cd = (e - gg) * (h - hh) - f * g;
                    if (ab == 0 || cd == 0) continue;
                    int a = e * (f - hh) - f * g;
                    int b = (e - ee) * f - f * g;
                    int c = g * (h - hh) - f * g;
                    int d = (e - gg) * h - f * g;
                    if (a % ab || b % ab || c % cd || d % cd) continue;
                    a /= ab, b /= ab, c /= cd, d /= cd;
                    if (a <= 0 || b <= 0 || c <= 0 || d <= 0) continue;
                    printf("[%d %d] [%d %d]  [%d %d]\n", a, b, e, f, ee * a + e, ff * b + f);
                    printf("[%d %d] [%d %d]  [%d %d]\n", c, d, g, h, gg * c + g, hh * d + h);
                    printf("\n");
                }
            }
        }
    }
    return 0;
}