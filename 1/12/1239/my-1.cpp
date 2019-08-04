#include <cstdio>
#include <cstring>

using namespace std;

const int MAX_N = 80 + 5;

char a[MAX_N], b[MAX_N];

int main() {
    scanf("%s%s", a, b);
    int A = strlen(a);
    int B = strlen(b);
    int ans = 0;
    for (int i = A < B ? A : B; i >= 1; i --) {
        if (strncmp(a, b + B - i, i) == 0 || strncmp(a + A - i, b, i) == 0) {
            ans = i;
            break;
        }
    }
    printf("%d\n", ans);
    return 0;
}