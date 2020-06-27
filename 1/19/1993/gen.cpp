#include <bits/stdc++.h>

using namespace std;

int main() {
    printf("%d %d\n", 80, 1);
    for (int i = 1; i <= 80; i ++) {
        printf("%d%c", i, i < 80 ? ' ' : '\n');
    }
    for (int i = 1; i <= 80; i ++) {
        printf("%d%c", 1000000, i < 80 ? ' ' : '\n');
    }
    return 0;
}