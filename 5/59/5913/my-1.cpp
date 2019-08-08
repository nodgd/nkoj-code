#include <cstdio>
#include <algorithm>

using namespace std;

const int MAX_N = 100000 + 5;

int N;
int a[MAX_N];
int b[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
    }
    int v, p;
    v = a[N];
    p = N;
    for (int tim = 1; ; tim ++) {
        bool flag = false;
        int t = a[N];
        for (int j = N - 1; j >= 1; j --) {
            if (a[j] > a[j + 1]) {
                a[j + 1] = a[j];
                flag = true;
            } else {
                a[j + 1] = t;
                t = a[j];
            }
        }
        a[1] = t;
        if (!flag) {
            break;
        }
        if (a[p] != v) {
            for (int j = 1; j <= N; j ++) {
                if (a[j] == v) {
                    p = j;
                    break;
                }
            }
            printf("%d %d\n", tim, p);
        }
    }
    return 0;
}