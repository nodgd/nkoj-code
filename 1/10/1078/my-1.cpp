#include <cstdio>

using namespace std;

int step = 0;

void hanoi(int k, char a, char b, char c) {
    if (k == 1) {
        printf("%c TO %c\n", a, c);
        step ++;
    } else {
        hanoi(k - 1, a, c, b);
        printf("%c TO %c\n", a, c);
        step ++;
        hanoi(k - 1, b, a, c);
    }
}

int main() {
    int n;
    scanf("%d", &n);
    hanoi(n, 'A', 'B', 'C');
    printf("%d\n", step);
    return 0;
}

