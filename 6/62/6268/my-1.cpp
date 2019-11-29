#include <bits/stdc++.h>

using namespace std;

char s[9 + 5];
int a[9 + 5];

void operation(int i, int b) {
    if (a[i] == b) {
        return;
    }
    if (i > 1) {
        operation(i - 1, 1);
        for (int j = i - 2; j >= 1; j --) {
            operation(j, 0);
        }
    }
    a[i] = b;
    printf("%c%d\n", b ? '+' : '-', i);
}

int main() {
    scanf("%s", s);
    assert(strlen(s) == 9);
    for (int i = 1; i <= 9; i ++) {
        a[i] = s[i - 1] - '0';
    }
    for (int i = 9; i >= 1; i --) {
        operation(i, 0);
    }
    return 0;
}