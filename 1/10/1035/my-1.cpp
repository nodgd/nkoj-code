#include <cstdio>
#include <cstring>

int a[505], b[505], f[505];
int main() {
    int n;
    scanf("%d", &n);
    while (n --) {
        int A,B;
        scanf("%d", &A);
        for (int i = 1; i <= A; i ++) {
            scanf("%d", &a[i]);
        }
        scanf("%d", &B);
        for (int j = 1; j <= B; j ++) {
            scanf("%d", &b[j]);
        }
        int ans = 0;
        memset(f, 0, sizeof(f));
        for (int i = 1; i <= A; i ++) {
            for (int j = 1, fm = 0; j <= B; j ++) {
                b[j] < a[i] ? (fm = fm < f[j] ? f[j] : fm) : a[i] == b[j] ? (f[j] = fm + 1) : 0;
                ans = ans < f[j] ? f[j] : ans;
            }
        }
        printf("%d\n", ans);
    }
    return 0;
}