#include <bits/stdc++.h>

using namespace std;

int n;

int main() {
    scanf("%d", &n);
    auto print_line = [] (int i) {
        for (int j = 1; j <= n - i; j ++) {
            printf("  ");
        }
        for (int j = 1; j <= n + i + i - 2; j ++) {
            printf("* ");
        }
        printf("\n");
    };
    for (int i = 1; i <= n; i ++) {
        print_line(i);
    }
    for (int i = n - 1; i >= 1; i --) {
        print_line(i);
    }
    return 0;
}