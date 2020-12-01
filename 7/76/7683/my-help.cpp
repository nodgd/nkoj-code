#include <bits/stdc++.h>

using namespace std;

char buf[20];

int main() {
    freopen("my-one.in", "r", stdin);
    freopen("my-one.out", "w", stdout);
    printf("const char one[15][15] = {\n");
    while (gets(buf) != NULL) {
        printf("    { ");
        for (char* p = buf; *p; p ++) {
            if ('1' <= *p && *p <= '9') {
                printf("'%c', ", *p - '1' + 'a');
            } else if (*p == '0') {
                printf("'%c', ", 9 + 'a');
            } else if ('a' <= *p && *p <= 'b') {
                printf("'%c', ", *p + 10);
            } else if (*p == '\\') {
                printf("'\\\\',");
            } else if (*p == '\'') {
                printf("'\\'',");
            } else {
                printf("'%c', ", *p);
            }
        }
        printf(" },\n");
    }
    printf("};\n");
    return 0;
}