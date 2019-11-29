#include <stdio.h>
#include <math.h>
int main() {
    double a, b, c;
    int k, i, j, f = 0, r, ov = 0;
    static char ans_[100], *ans = ans_ + 5;
    scanf("%lf%lf%d", &a, &b, &k);
    c = pow(a, b);
    if (c == 0) {
        printf("0\n");
        return 0;
    }
    sprintf(ans, "%.20lf", c);
    // printf("ans=%s\n", ans);
    for (i = 0; ans[i] == '-' || ans[i] == '0' || ans[i] == '.'; i ++) {
        if (ans[i] == '.') {
            f = 1;
        }
    }
    for (j = k; j >= 1; i ++) {
        j -= ans[i] >= '0' && ans[i] <= '9';
        if (ans[i] == '.') {
            f = 1;
        }
    }
    i --;
    // printf("i=%d, f=%d\n", i, f);
    char up = ans[i + 1] == '.' ? ans[i + 2] : ans[i + 1];
    ans[i] += up >= '5';
    if (f) {
        r = i;
        ans[i + 1] = 0;
    } else {
        for (j = i + 1; ans[j] != '.'; j ++) {
            ans[j] = '0';
        }
        r = j - 1;
        ans[j] = 0;
    }
    // printf("r=%d,ans=%s\n", r, ans);
    while (ans[i] == '9' + 1) {
        if (ans[i - 1] == '.') {
            ans[i - 2] ++;
            ans[i] -= 10;
            i -= 2;
        } else if (ans[i - 1] >= '0' && ans[i - 1] <= '9') {
            ans[i - 1] ++;
            ans[i] -= 10;
            i --;
            if (ans[i] == '1') {
                int ov_ = 1;
                for (int x = 0; x < i; x ++) {
                    if (ans[x] >= '1' && ans[x] <= '9') {
                        ov_ = 0;
                    }
                }
                ov = ov_;
            }
        } else {
            // printf("else i = %d\n", i);
            ans[i] -= 10;
            if (ans[i - 1] == '-') {
                ans[i - 2] = '-';
                ans[i - 1] = '1';
                ans --;
            } else {
                ans[i - 1] = '1';
                ans --;
            }
            ov = 1;
            break;
        }
    }
    if (ov) {
        // printf("ans=%s\n", ans);
        f = 0;
        for (i = 0; ans[i] == '-' || ans[i] == '-' || ans[i] == '0'; i ++) {
            if (ans[i] == '.') {
                f = 1;
            }
        }
        for (j = k; j >= 1; i ++) {
            j -= ans[i] >= '0' && ans[i] <= '9';
            if (ans[i] == '.') {
                f = 1;
            }
        }
        // printf("i=%d,f=%d\n", i, f);
        if (f) {
            ans[i + 1] = 0;
        }
    }
    printf("%s\n", ans);
    return 0;
}