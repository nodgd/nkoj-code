#include <bits/stdc++.h>

using namespace std;

int T;
long long a[3], ans;
int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%lld%lld%lld", &a[0], &a[1], &a[2]);
        sort(a, a + 2);
        if ((a[1] - a[0]) % 2 || (a[2] - a[1]) % 2) {
            printf("-1\n");
            continue;
        }

        a[0] = a[2] - a[0];
        a[1] = a[2] - a[1];
        if (a[0] <= a[1] * 2 && 
            a[0] * 2 >= a[1] &&
            (a[0] + a[1]) % 6 == 0) {
            ans = min(ans, (a[0] + a[1]) / 6);
        }
        if (a[0] + 2 <= (a[1] - 2) * 2 &&
            (a[0] + 2) * 2 >= a[1] - 2 && 
            (a[0] + a[1]) % 6 == 0) {
            ans = min(ans, (a[0] + a[1]) / 6 + 1);
        }
        if (a[0] - 2 <= (a[1] + 2) * 2 &&
            (a[0] - 2) * 2 >= a[1] + 2 && 
            (a[0] + a[1]) % 6 == 0) {
            ans = min(ans, (a[0] + a[1]) / 6 + 1);
        }
        a[0] = a[2] - a[0];
        a[1] = a[2] - a[1];

        a[1] = a[1] - a[0];
        a[2] = a[2] - a[0];
        if (a[1] * 2 >= a[2] &&
            a[1] <= a[2] * 2) {
            ans = min(ans, (a[1] + a[2]) / 6);
        }
        if ((a[1] + 2) * 2 >= a[2] - 2 && 
            a[1] + 2 <= (a[2] - 2) * 2 &&
            ) {
            ans = min(ans, (a[1] + a[2]) / 6 + 1);
        }
        


        



    }



    
}