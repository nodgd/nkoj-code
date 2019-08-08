#include <cstdio>
#include <cmath>

using namespace std;

int main() {
    double H, h, D, ans, t1, t2;
    scanf("%lf%lf%lf", &H, &h, &D);
    ans = h;
    t2 = D * h / H;
    ans = ans < t2 ? t2 : ans;
    t1 = H - sqrt(D * (H - h));
    t2 = D + H - 2 * sqrt(D * (H - h));
    ans = 0 <= t1 && t1 <= h && ans < t2 ? t2 : ans;
    printf("%.3lf\n", ans);
    return 0;
}