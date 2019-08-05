#include <cstdio>
#include <cstring>

using namespace std;

const int MAX_N = 3000 + 5;

int n;
char a[MAX_N], b[MAX_N * 2];

int main() {
    scanf("%s%s", a, b);
    n = strlen(a);
    strncpy(b + n, b, n);
    int ans = -1;
    for (int i = 0; i < n; i ++) {
        if (strncmp(b + i, a, n) == 0) {
            ans = i;
            break;
        }
    }
    if (ans == -1) {
        printf("we le ni hao!\n");
    } else {
        printf("%d\n", ans);
    }
    return 0;
}