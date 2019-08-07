#include <cstdio>
#include <cstring>

const int MAX_LEN = 200 + 5;

int cmp(char * const a, char * const b) {
    int aLen = strlen(a);
    int bLen = strlen(b);
    char * ap = strstr(a, ".");
    int ad = ap == NULL ? aLen : ap - a;
    char * bp = strstr(b, ".");
    int bd = bp == NULL ? bLen : bp - b;
    if (ad < bd) {
        return -1;
    } else if (ad > bd) {
        return 1;
    }
    for (int i = 0; i < ad; i ++) {
        if (a[i] < b[i]) {
            return -1;
        } else if (a[i] > b[i]) {
            return 1;
        }
    }
    for (int i = ad + 1; i < aLen || i < bLen; i ++) {
        if (a[i] == 0) {
            a[i] = '0';
        }
        if (b[i] == 0) {
            b[i] = '0';
        }
        if (a[i] < b[i]) {
            return -1;
        } else if (a[i] > b[i]) {
            return 1;
        }
    }
    return 0;
}

int main() {
    static char a[MAX_LEN];
    static char b[MAX_LEN];
    scanf("%s", a);
    scanf("%s", b);
    int ans = cmp(a, b);
    if (ans == -1) {
        printf("<\n");
    } else if (ans == 1) {
        printf(">\n");
    } else {
        printf("=\n");
    }
    return 0;
}