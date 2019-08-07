#include <cstdio>
#include <cstring>

const int MAX_LEN = 300 + 5;

char a[MAX_LEN];

int main() {
    scanf("%s", a);
    int aLen = strlen(a);
    for (int i = 0, flag = 0; i < aLen; i ++) {
        if ((~ flag & 1) && (i + 1 == aLen ||a[i] > a[i + 1])) {
            flag |= 1;
        } else if (a[i] > '0') {
            printf("%c", a[i]);
            flag |= 2;
        } else if (flag & 2) {
            printf("%c", a[i]);
        }
    }
    printf("\n");
    return 0;
}