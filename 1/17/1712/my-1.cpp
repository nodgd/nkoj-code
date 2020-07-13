#include <bits/stdc++.h>

using namespace std;

int main() {
    int a, b, c, d, e, f, ans = 0;
    cin >> a >> b >> c >> d >> e >> f;
    ans += f;
    // printf("6: %d\n", ans);
    
    int a0 = min(a, e * 11);
    a -= a0;
    ans += e;
    // printf("5: %d\n", ans);
    
    int b1 = min(b, d * 5);
    int a1 = min(a, (d * 5 - b1) * 4);
    // printf("d=%d, b=%d, a=%d: b1=%d, a1=%d\n", d, b, a, b1, a1);
    b -= b1;
    a -= a1;
    ans += d;
    // printf("4: %d\n", ans);
    
    ans += c / 4;
    c %= 4;
    int b2 = min(b, c == 1 ? 5 : c == 2 ? 3 : c == 3 ? 1 : 0);
    int a2 = min(a, (c == 1 ? 27 : c == 2 ? 18 : c == 3 ? 9 : 0) - b2 * 4);
    // printf("c=%d, b=%d, a=%d: b2=%d, a2=%d\n", c, b, a, b2, a2);
    b -= b2;
    a -= a2;
    ans += c > 0;
    // printf("3: %d\n", ans);

    ans += b / 9;
    b %= 9;
    int a3 = min(a, b ? 36 - b * 4 : 0);
    a -= a3;
    ans += b > 0;
    // printf("2: %d\n", ans);

    // printf("a=%d\n", a);
    ans += (a + 35) / 36;
    printf("%d\n", ans);
    return 0;
}