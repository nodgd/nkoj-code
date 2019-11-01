#include<bits/stdc++.h>

using namespace std;
 
int main() {
    int x, y, ans;
    scanf("%d%d", &x, &y);
    if((x == 0 || x == 1) && y == 0) {
        ans = 0;
    } else if (x < 0 && abs(x) > y && y >= x) {
        ans = -4 * x - 1;
    } else if (x > 0 && x >= y && y > -x + 1) {
        ans = 4 * x - 3;
    } else if (y > 0) {
        ans = 4 * y - 2;
    } else {
        ans = -4 * y;
    }
    printf("%d\n", ans);
    return 0;
}