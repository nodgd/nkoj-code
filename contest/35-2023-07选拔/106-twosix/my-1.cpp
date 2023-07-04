#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 500000 + 5;

int ans2, ans6;
char a[MAX_N];

int main() {
    scanf("%s", a + 1);
    for (int i = 1; a[i + 2]; i ++) {
        ans2 += strncmp(a + i, "010", 3) == 0;
        ans6 += strncmp(a + i, "110", 3) == 0;
    }
    ans2 = ans2 + 1 >> 1;
    printf("%d\n%d\n", ans2, ans6);
    return 0;
}