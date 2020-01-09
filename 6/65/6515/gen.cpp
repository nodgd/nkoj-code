#include <bits/stdc++.h>

using namespace std;

int main() {
    srand(time(0));
    for (int i = 0; i < 1e9; i += rand());
    freopen("data/data20.in", "w", stdout);
    int W = 500;
    int w = W - rand() % (W / 4);
    int H = log2(w) + 1;
    int h = rand() % (w - H + 1) + H;
    printf("%d %d\n", w, h);
    return 0;
}