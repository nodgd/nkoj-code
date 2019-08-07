#include <cstdio>

using namespace std;

void solve(int k, int x, int y, int X, int Y) {
    int m = 1 << k - 1;
    int d = (X >= x + m) * 2 + (Y >= y + m) + 1;
    printf("%d %d %d\n", x + m - (d >= 3), y + m - !(d % 2), d);
    if (k > 1) {
        d == 1 ? solve(k - 1, x, y, X, Y)         : solve(k - 1, x, y, x + m - 1, y + m - 1);
        d == 2 ? solve(k - 1, x, y + m, X, Y)     : solve(k - 1, x, y + m, x + m - 1, y + m);
        d == 3 ? solve(k - 1, x + m, y, X, Y)     : solve(k - 1, x + m, y, x + m, y + m - 1);
        d == 4 ? solve(k - 1, x + m, y + m, X, Y) : solve(k - 1, x + m, y + m, x + m, y + m);
    }
}

int main() {
    int k, x, y;
    scanf("%d%d%d", &k, &x, &y);
    solve(k, 1, 1, x, y);
    return 0;
}