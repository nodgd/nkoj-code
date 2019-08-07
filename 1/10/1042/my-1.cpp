#include <cstdio>

const int MAX_N = 100 + 5;

int N;
int a[MAX_N];
int fl[MAX_N], fr[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    for (int i = 1; i <= N; i ++) {
        fl[i] = 1;
        for (int j = 1; j < i; j ++) {
            if (a[j] < a[i] && fl[i] < fl[j] + 1) {
                fl[i] = fl[j] + 1;
            }
        }
    }
    for (int i = N; i >= 1; i --) {
        fr[i] = 1;
        for (int j = N; j > i; j --) {
            if (a[i] > a[j] && fr[i] < fr[j] + 1) {
                fr[i] = fr[j] + 1;
            }
        }
    }
    int ans = 0;
    for (int i = 1; i <= N; i ++) {
        if (ans < fl[i] + fr[i] - 1) {
            ans = fl[i] + fr[i] - 1;
        }
    }
    printf("%d\n", N - ans);
    return 0;
}