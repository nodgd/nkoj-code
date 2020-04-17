#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 150000 + 5;

int N, M, P, n;
int a[MAX_N], b[10], c[MAX_N * 3];

int main() {
    scanf("%d%d%d", &N, &M, &P);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    long long L = 0;
    printf("#define ANS\n");
    printf("const int ans[][6]={\n");
    while (M --) {
        int op, l, r, x;
        scanf("%d%d%d", &op, &l, &r);
        L += r - l + 1;
        if (op == 1) {
            scanf("%d", &x);
            for (int i = l; i <= r; i ++) {
                a[i] = x;
            }
        } else if (op == 2) {
            for (int i = l; i <= r; i ++) {
                a[i] ++;
            }
        } else {
            for (int i = l; i <= r; i ++) {
                c[a[i]] ++;
            }
            int cc = (P * (r - l + 1) + 99) / 100;
            n = 0;
            for (int i = l; i <= r; i ++) {
                if (c[a[i]] >= cc) {
                    b[++ n] = a[i];
                }
                c[a[i]] = 0;
            }
            sort(b + 1, b + 1 + n);
            printf("{%d,", n);
            for (int i = 1; i <= n; i ++) {
                printf("%d,", b[i]);
            }
            printf("},\n");
        }
    }
    printf("};\n");
    fprintf(stderr, "clock=%d L=%lld\n", clock(), L);

    FILE* f = fopen("spj_template.c", "r");
    for (char c; (c = fgetc(f)) != -1; putchar(c));
    fclose(f);

    return 0;
}