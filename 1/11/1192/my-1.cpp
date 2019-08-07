#include <cstdio>

using namespace std;

const int MAX_N = 100000 + 5;

int N, M;
int a[MAX_N];

bool check(int x) {
    int y = 0, c = 1;
    for (int i = 1; i <= N && c <= M; i ++) {
        if (y + a[i] <= x) {
            y += a[i];
        } else {
            c ++;
            y = a[i];
        }
    }
    return c <= M;
}

int main() {
    scanf("%d%d", &N, &M);
    int l = 0, r = 0;
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &a[i]);
        l = l < a[i] ? a[i] : l;
        r += a[i];
    }
    while (l < r) {
        int mid = l + r >> 1;
        if (check(mid)) {
            r = mid;
        } else {
            l = mid + 1;
        }
    }
    printf("%d\n", l);
    return 0;
}