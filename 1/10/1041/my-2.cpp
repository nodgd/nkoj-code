#include <cstdio>

const int MAX_LEN = 13 + 5;

char a[MAX_LEN];

int main() {
    scanf("%s", a + 1);
    int sum = 0;
    for (int i = 1, j = 1; i <= 12; i ++) {
        if ('0' <= a[i] && a[i] <= '9') {
            sum += (a[i] - '0') * j;
            j ++;
        }
    }
    sum %= 11;
    sum = sum < 10 ? '0' + sum : 'X';
    if (sum == a[13]) {
        printf("Right\n");
    } else {
        a[13] = sum;
        printf("%s\n", a + 1);
    }
    return 0;
}