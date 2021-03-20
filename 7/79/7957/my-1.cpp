#include <bits/stdc++.h>

using namespace std;

int main() {
    int T;
    for (scanf("%d", &T); T --; ) {
        double l, d;
        scanf("%lf%lf", &l, &d);
        printf("%.6lf\n", l > d ? log(l / d) + 1 : 0);
    }
    return 0;
}